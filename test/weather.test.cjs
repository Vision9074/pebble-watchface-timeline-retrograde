// Runs src/pkjs/index.js against a fake phone: node --test
const test = require('node:test');
const assert = require('node:assert');
const fs = require('fs');
const path = require('path');
const vm = require('vm');

const SOURCE = fs.readFileSync(path.join(__dirname, '../src/pkjs/index.js'), 'utf8');

function phone(settings, opts = {}) {
  const p = { sent: [], urls: [], xhrs: [], subs: [], timers: new Map(), handlers: {}, gps: 0, logs: [] };
  p.store = { 'clay-settings': JSON.stringify(settings) };
  let id = 0;
  const Pebble = {
    addEventListener: (n, f) => { p.handlers[n] = f; },
    sendAppMessage: m => { p.sent.push(m.WeatherTemp); },
  };
  if (!opts.old) Pebble.subscribeToSource = r => {
    if (opts.throws) throw new Error('nope');
    const s = { ...r, live: true, unsubscribe() { s.live = false; } };
    p.subs.push(s);
    return s;
  };
  const ctx = {
    Pebble, JSON, console: { log: m => p.logs.push(m) },
    require: n => (n === '@rebble/clay' ? function Clay() { } : []),
    localStorage: { getItem: k => p.store[k] ?? null, setItem: (k, v) => { p.store[k] = v; } },
    navigator: { geolocation: { getCurrentPosition: ok => { p.gps++; ok({ coords: { latitude: 43.66, longitude: -70.26 } }); } } },
    setTimeout: (f, ms) => { p.timers.set(++id, { f, ms }); return id; },
    clearTimeout: t => p.timers.delete(t),
    setInterval: f => { p.tick = f; },
    XMLHttpRequest: function () {
      this.open = (m, u) => { this.url = u; };
      this.send = () => { p.urls.push(this.url); p.xhrs.push(this); };
    },
  };
  vm.runInNewContext(SOURCE, ctx);
  p.runTimers = () => { const due = [...p.timers.values()]; p.timers.clear(); due.forEach(t => t.f()); };
  p.sub = item => p.subs.filter(s => s.live && s.item === item).pop();
  p.places = list => p.sub('weather_location').onData({ instances: list });
  p.weather = (...temps) => p.sub('location').onData({ instances: temps.map(([instanceId, value, unit]) =>
    ({ instanceId, properties: { temperature: { numericValue: { value, unit } } } })) });
  p.meteo = value => { const x = p.xhrs.pop(); x.responseText = JSON.stringify({ current: { temperature_2m: value } }); x.onload(); };
  p.save = s => { p.store['clay-settings'] = JSON.stringify(s); p.handlers.webviewclosed(); p.runTimers(); };
  p.handlers.ready();
  return p;
}

const F = { TopWidget: 'weather', TempUnits: 'f', WeatherLocation: '' };
const C = { ...F, TempUnits: 'c' };
const HERE = [{ instanceId: 'paris', properties: {} }, { instanceId: 'here', properties: { current: { boolean: { value: true } } } }];

test('uses the current location, not the first saved place', () => {
  const p = phone(F);
  p.places(HERE);
  p.weather(['paris', 50, '°F'], ['here', 31, '°F']);
  assert.deepEqual(p.sent, [31]);
  p.runTimers();
  assert.deepEqual([p.urls.length, p.gps], [0, 0]);
});

test('works whichever source answers first', () => {
  const p = phone(F);
  p.weather(['paris', 50, '°F'], ['here', 31, '°F']);
  assert.deepEqual(p.sent, []);
  p.places(HERE);
  assert.deepEqual(p.sent, [31]);
});

test('converts to the unit chosen in the settings', () => {
  for (const [s, v, unit, out] of [[F, 0, '°C', 32], [C, 32, '°F', 0], [C, -5, '°C', -5], [F, -40, '°C', -40]]) {
    const p = phone(s);
    p.places(HERE);
    p.weather(['here', v, unit]);
    assert.equal(p.sent[0], out);
  }
});

test('sends only changes, and repeats the reading on refresh', () => {
  const p = phone(F);
  p.places(HERE);
  p.weather(['here', 31, '°F']);
  p.weather(['here', 31, '°F']);
  p.weather(['here', 32, '°F']);
  assert.deepEqual(p.sent, [31, 32]);
  p.tick();
  assert.deepEqual(p.sent, [31, 32, 32]);
  assert.equal(p.subs.length, 2);
});

test('a typed place goes straight to Open-Meteo', () => {
  const p = phone({ ...F, WeatherLocation: '43.66,-70.26' });
  assert.equal(p.subs.length, 0);
  p.meteo(40.4);
  assert.deepEqual([p.sent, p.gps], [[40], 0]);
});

test('no plugin support, a throw, an error or silence each fall back once', () => {
  const runs = [
    phone(F, { old: true }),
    phone(F, { throws: true }),
    (() => { const p = phone(F); p.sub('location').onError({ code: 'PLUGIN_UNAVAILABLE' }); p.sub('weather_location').onError({ code: 'PERMISSION_DENIED' }); return p; })(),
    (() => { const p = phone(F); p.runTimers(); return p; })(),
    (() => { const p = phone(F); p.places([HERE[0]]); return p; })(),
    (() => { const p = phone(F); p.places(HERE); p.weather(['paris', 50, '°F']); return p; })(),
    (() => { const p = phone(F); p.places(HERE); p.weather(['here', 32767, '°F']); return p; })(),
    (() => { const p = phone(F); p.places(HERE); p.weather(['here', 32, undefined]); return p; })(),
    (() => { const p = phone(F); p.places([]); return p; })(),
  ];
  runs.forEach((p, i) => {
    p.runTimers();
    assert.equal(p.urls.length, 1, 'case ' + i);
    p.meteo(20);
    assert.deepEqual(p.sent, [20], 'case ' + i);
  });
});

test('the app\'s reading wins over a late Open-Meteo answer', () => {
  const p = phone(F);
  p.runTimers();
  p.places(HERE);
  p.weather(['here', 31, '°F']);
  p.meteo(20);
  assert.deepEqual(p.sent, [31]);
});

test('one error after a good reading does not switch provider', () => {
  const p = phone(F);
  p.places(HERE);
  p.weather(['here', 31, '°F']);
  p.sub('location').onError({ code: 'TIMEOUT' });
  assert.equal(p.urls.length, 0);
});

test('losing the reading falls back, then retries the app on refresh', () => {
  const p = phone(F);
  p.places(HERE);
  p.weather(['here', 31, '°F']);
  p.weather();
  assert.equal(p.urls.length, 1);
  p.tick();
  p.places(HERE);
  p.weather(['here', 33, '°F']);
  assert.deepEqual(p.sent, [31, 33]);
  assert.equal(p.subs.filter(s => s.live).length, 2);
});

test('changing settings resubscribes and ignores old answers', () => {
  const p = phone(F);
  p.places(HERE);
  p.weather(['here', 32, '°F']);
  const old = p.sub('location');
  p.save(C);
  old.onData({ instances: [] });
  p.places(HERE);
  p.weather(['here', 32, '°F']);
  assert.deepEqual(p.sent, [32, 0]);
  p.save({ TopWidget: 'battery' });
  assert.equal(p.subs.filter(s => s.live).length, 0);
  p.tick();
  p.runTimers();
  assert.equal(p.urls.length, 0);
});

test('does nothing when no slot shows weather', () => {
  const p = phone({ TopWidget: 'battery' });
  assert.deepEqual([p.subs.length, p.urls.length, p.gps], [0, 0, 0]);
});

test('the lower slot counts too', () => {
  const p = phone({ TopWidget: 'battery', BottomWidget: 'weather', TempUnits: 'f' });
  assert.equal(p.subs.length, 2);
});
