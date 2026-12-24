var Clay = require('@rebble/clay');
var clayConfig = require('./config');

var clay = new Clay(clayConfig);

// The phone finds the temperature and pushes it over AppMessage. It comes from
// the Pebble app's own weather where possible, and from Open-Meteo otherwise.
// Open-Meteo and its geocoder need no API key or account.
var WEATHER_URL = 'https://api.open-meteo.com/v1/forecast';
var GEOCODE_URL = 'https://geocoding-api.open-meteo.com/v1/search';
var REFRESH_MS = 30 * 60 * 1000;
var PLUGIN_WAIT_MS = 10 * 1000;
var LOCATION_OPTIONS = { timeout: 15000, maximumAge: 10 * 60 * 1000 };
var GEOCODE_CACHE = 'timeline-geocode';

function settings() {
    try {
        var stored = localStorage.getItem('clay-settings');
        return stored ? JSON.parse(stored) : null;
    } catch (e) {
        console.log('timeline: could not read stored settings');
        return null;
    }
}

function temperatureUnit() {
    var s = settings();
    return (s && s.TempUnits === 'c') ? 'celsius' : 'fahrenheit';
}

function weatherWanted() {
    var s = settings();
    return !!s && (s.TopWidget === 'weather' || s.BottomWidget === 'weather');
}

function chosenPlace() {
    var s = settings();
    return (s && s.WeatherLocation ? String(s.WeatherLocation) : '').trim();
}

// A pair of numbers is used directly, bypassing the geocoder.
function parseCoordinates(place) {
    var m = place.match(/^\s*(-?\d+(?:\.\d+)?)\s*[, ]\s*(-?\d+(?:\.\d+)?)\s*$/);
    if (!m)
        return null;
    var lat = parseFloat(m[1]);
    var lon = parseFloat(m[2]);
    if (lat < -90 || lat > 90 || lon < -180 || lon > 180)
        return null;
    return { lat: lat, lon: lon };
}

// Cached against the exact text that produced it, so editing the setting
// invalidates the entry.
function cachedPlace(place) {
    try {
        var raw = localStorage.getItem(GEOCODE_CACHE);
        if (!raw)
            return null;
        var hit = JSON.parse(raw);
        return hit && hit.place === place ? hit : null;
    } catch (e) {
        return null;
    }
}

function rememberPlace(place, lat, lon) {
    try {
        localStorage.setItem(GEOCODE_CACHE,
            JSON.stringify({ place: place, lat: lat, lon: lon }));
    } catch (e) {
        console.log('timeline: could not cache the location lookup');
    }
}

function resolvePlace(place, done) {
    var literal = parseCoordinates(place);
    if (literal) {
        done(literal.lat, literal.lon);
        return;
    }

    var hit = cachedPlace(place);
    if (hit) {
        done(hit.lat, hit.lon);
        return;
    }

    var xhr = new XMLHttpRequest();
    xhr.onload = function () {
        try {
            var data = JSON.parse(xhr.responseText);
            if (!data.results || !data.results.length) {
                // Send nothing; the complication keeps its last reading.
                console.log('timeline: no place found for "' + place + '"');
                return;
            }
            var found = data.results[0];
            rememberPlace(place, found.latitude, found.longitude);
            done(found.latitude, found.longitude);
        } catch (e) {
            console.log('timeline: unreadable geocoding response');
        }
    };
    xhr.onerror = function () { console.log('timeline: geocoding request failed'); };
    xhr.open('GET', GEOCODE_URL + '?count=1&format=json&name=' + encodeURIComponent(place));
    xhr.send();
}

function sendTemperature(value) {
    Pebble.sendAppMessage({ WeatherTemp: Math.round(value) },
        function () { },
        function (e) {
            console.log('timeline: weather send failed - ' +
                (e && e.error ? e.error.message : 'unknown'));
        });
}

// Open-Meteo: used for a typed location, and whenever the Pebble app's own
// weather has nothing for where the phone is.

function readTemperature(lat, lon, run) {
    var url = WEATHER_URL +
        '?latitude=' + lat.toFixed(3) +
        '&longitude=' + lon.toFixed(3) +
        '&current=temperature_2m' +
        '&temperature_unit=' + temperatureUnit();

    var xhr = new XMLHttpRequest();
    xhr.onload = function () {
        // The settings changed, or the Pebble app answered, while this was out.
        if (run !== currentRun || reading !== null)
            return;
        try {
            var data = JSON.parse(xhr.responseText);
            var value = data.current.temperature_2m;
            if (typeof value !== 'number')
                throw new Error('no temperature');
            sendTemperature(value);
        } catch (e) {
            console.log('timeline: unreadable weather response');
        }
    };
    xhr.onerror = function () { console.log('timeline: weather request failed'); };
    xhr.open('GET', url);
    xhr.send();
}

function fetchFromOpenMeteo() {
    var run = currentRun;
    var place = chosenPlace();
    if (place) {
        resolvePlace(place, function (lat, lon) { readTemperature(lat, lon, run); });
        return;
    }

    navigator.geolocation.getCurrentPosition(function (pos) {
        readTemperature(pos.coords.latitude, pos.coords.longitude, run);
    }, function (err) {
        console.log('timeline: location unavailable - ' + err.message);
    }, LOCATION_OPTIONS);
}

// The Pebble app's weather, from whichever weather plugin the user prefers.
// There is one instance per place saved in the app, and preferences/
// weather_location says, under the same ids, which one is where the phone is.

var currentRun = 0;         // Bumped on every restart, so late answers are dropped.
var subscriptions = [];
var weatherInstances = null;
var currentPlaceId = null;
var reading = null;         // Temperature in the chosen unit, once the app has one.
var fallbackTimer = null;
var fellBack = false;       // One Open-Meteo fetch per restart, however many errors.

function stopPlugin() {
    subscriptions.forEach(function (s) {
        try {
            s.unsubscribe();
        } catch (e) {
            console.log('timeline: could not end a weather subscription');
        }
    });
    subscriptions = [];
    clearTimeout(fallbackTimer);
    weatherInstances = null;
    currentPlaceId = null;
    reading = null;
    fellBack = false;
}

function fallBack(reason) {
    if (fellBack || reading !== null)
        return;
    fellBack = true;
    clearTimeout(fallbackTimer);
    console.log('timeline: using Open-Meteo - ' + reason);
    fetchFromOpenMeteo();
}

// The reading names its own unit, which need not be the one chosen here.
function temperatureOf(instance) {
    var property = instance.properties && instance.properties.temperature;
    var numeric = property && property.numericValue;
    if (!numeric || typeof numeric.value !== 'number')
        return null;
    var isF = numeric.unit === '°F';
    if (!isF && numeric.unit !== '°C')
        return null;
    var celsius = isF ? (numeric.value - 32) * 5 / 9 : numeric.value;
    // The app marks a missing temperature with a huge number.
    if (!(Math.abs(celsius) < 100))
        return null;
    var wantF = temperatureUnit() === 'fahrenheit';
    if (wantF === isF)
        return numeric.value;
    return wantF ? celsius * 9 / 5 + 32 : celsius;
}

function usePluginReading() {
    if (!weatherInstances || currentPlaceId === null)
        return;     // Still waiting for one of the two; the timer covers it.

    var next = null;
    weatherInstances.forEach(function (instance) {
        if (instance.instanceId === currentPlaceId)
            next = temperatureOf(instance);
    });
    if (next === null) {
        reading = null;
        fallBack('the Pebble app has no reading for this location');
        return;
    }

    var changed = reading === null || Math.round(reading) !== Math.round(next);
    if (reading === null)
        console.log('timeline: using the Pebble app\'s weather');
    reading = next;
    clearTimeout(fallbackTimer);
    if (changed)
        sendTemperature(reading);
}

function subscribe(category, item, property, run, onInstances) {
    subscriptions.push(Pebble.subscribeToSource({
        category: category,
        item: item,
        properties: [property],
        onData: function (envelope) {
            if (run === currentRun)
                onInstances((envelope && envelope.instances) || []);
        },
        onError: function (err) {
            if (run !== currentRun)
                return;
            var code = (err && err.code) || 'UNKNOWN';
            // Once there is a reading, one bad update is not worth switching
            // providers for.
            if (reading === null)
                fallBack(category + '/' + item + ' ' + code);
        }
    }));
}

function startPlugin() {
    var run = currentRun;
    fallbackTimer = setTimeout(function () {
        if (run === currentRun)
            fallBack('no answer from the Pebble app');
    }, PLUGIN_WAIT_MS);

    try {
        subscribe('preferences', 'weather_location', 'current', run, function (places) {
            currentPlaceId = null;
            places.forEach(function (place) {
                var current = place.properties && place.properties.current;
                if (currentPlaceId === null && current && current.boolean && current.boolean.value)
                    currentPlaceId = place.instanceId;
            });
            if (currentPlaceId === null) {
                reading = null;
                fallBack('the Pebble app does not follow the current location');
                return;
            }
            usePluginReading();
        });
        subscribe('weather', 'location', 'temperature', run, function (instances) {
            weatherInstances = instances;
            usePluginReading();
        });
    } catch (e) {
        fallBack('subscribing failed');
    }
}

function startWeather() {
    currentRun++;
    stopPlugin();
    if (!weatherWanted())
        return;

    // The app only knows its own saved places, so a typed one is looked up here.
    // Pebble apps before 2.0.0 have no plugins at all.
    if (chosenPlace() || typeof Pebble.subscribeToSource !== 'function')
        fetchFromOpenMeteo();
    else
        startPlugin();
}

// The app pushes its own changes. This repeats the last one, in case the watch
// missed it, and otherwise tries everything again.
function refreshWeather() {
    if (reading !== null)
        sendTemperature(reading);
    else
        startWeather();
}

Pebble.addEventListener('ready', function () {
    startWeather();
    setInterval(refreshWeather, REFRESH_MS);
});

// Settings may have changed the units, location, or enabled weather at all.
Pebble.addEventListener('webviewclosed', function () {
    setTimeout(startWeather, 1000);
});
