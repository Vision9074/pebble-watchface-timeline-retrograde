// Clay settings page. Not affiliated with or endorsed by Xeric Watches;
// colorway names identify the models each dial is drawn from. See NOTICE.

var WIDGET_OPTIONS = [
    { label: "Time", value: "time" },
    { label: "Date", value: "date" },
    { label: "Battery", value: "battery" },
    { label: "Steps", value: "steps" },
    { label: "Heart Rate", value: "heart" },
    { label: "Weather", value: "weather" },
    { label: "Nothing", value: "none" }
];

module.exports = [
    {
        type: "heading",
        defaultValue: "Timeline Retrograde"
    },
    {
        type: "text",
        defaultValue: "Pick a dial from the Xeric Timeline Retrograde range."
    },
    {
        type: "section",
        items: [
            {
                type: "select",
                messageKey: "Colorway",
                defaultValue: "prism",
                label: "Colorway",
                options: [
                    { label: "Prism", value: "prism" },
                    { label: "Purple", value: "purple" },
                    { label: "Mint", value: "mint" },
                    { label: "Gold Black", value: "goldblack" },
                    { label: "Blue", value: "blue" },
                    { label: "Two-tone Gold Silver", value: "twotone" },
                    { label: "Salmon", value: "salmon" },
                    { label: "All Silver", value: "silver" }
                ]
            },
            {
                type: "toggle",
                messageKey: "ShowDate",
                label: "Date Aperture",
                description: "The round date window on the dial, separate from the complications below.",
                defaultValue: true
            },
            {
                type: "toggle",
                messageKey: "MinuteHighlight",
                label: "Minute Highlight",
                description: "Marks the current minute on the scale and prints its value. No mechanical watch does this, so it is off by default.",
                defaultValue: false
            }
        ]
    },
    {
        type: "section",
        items: [
            {
                type: "heading",
                defaultValue: "Complications"
            },
            {
                type: "select",
                messageKey: "TopWidget",
                defaultValue: "battery",
                label: "Upper Left",
                options: WIDGET_OPTIONS
            },
            {
                type: "select",
                messageKey: "BottomWidget",
                defaultValue: "steps",
                label: "Lower Left",
                options: WIDGET_OPTIONS
            },
            {
                type: "select",
                messageKey: "DateFormat",
                defaultValue: "wd_d",
                label: "Date Format",
                description: "Used when a complication is set to Date. Only formats that fit a slot are offered.",
                options: [
                    { label: "Tue 4", value: "wd_d" },
                    { label: "Tue 04", value: "wd_dd" },
                    { label: "Aug 4", value: "mon_d" },
                    { label: "4 Aug", value: "d_mon" },
                    { label: "8/4", value: "md" },
                    { label: "4/8", value: "dm" },
                    { label: "08-04", value: "mmdd" },
                    { label: "Tue", value: "wd" }
                ]
            },
            {
                type: "select",
                messageKey: "TempUnits",
                defaultValue: "f",
                label: "Temperature",
                description: "Used when a complication is set to Weather. Readings come from the Pebble app's weather, or from Open-Meteo when it has none. Neither needs an account.",
                options: [
                    { label: "Fahrenheit", value: "f" },
                    { label: "Celsius", value: "c" }
                ]
            },
            {
                type: "input",
                messageKey: "WeatherLocation",
                defaultValue: "",
                label: "Weather Location",
                description: "Leave blank to use the phone's location. Otherwise readings come from Open-Meteo: enter a place name like Portland, Maine, a US ZIP code, or coordinates as 43.66,-70.26.",
                attributes: {
                    placeholder: "Phone location",
                    maxlength: 64
                }
            }
        ]
    },
    {
        type: "submit",
        defaultValue: "Save Settings"
    },
    {
        type: "text",
        defaultValue: "An unofficial homage, not affiliated with or endorsed by Xeric Watches. \"Xeric\" and \"Timeline Retrograde\" are their trademarks, used here only to identify the watch this face is inspired by."
    }
];
