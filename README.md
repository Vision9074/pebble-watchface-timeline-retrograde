# Timeline Retrograde

An unofficial Pebble watchface inspired by the [Xeric Timeline Retrograde
Automatic](https://www.xeric.com/collections/timeline-retrograde-automatic-watches).

Builds for the five rectangular platforms: **emery** (Pebble Time 2, 200×228,
colour), **basalt** (Pebble Time, 144×168, colour), and **aplite**, **diorite**
and **flint** (144×168, black and white). The round platforms — chalk and
gabbro — are not supported: the pivot sits on the left edge of the dial and the
two complications live in the corners beside it, and a circle has no corners to
put them in.

> Not affiliated with, endorsed by, or produced by Xeric Watches. "Xeric" and
> "Timeline Retrograde" are their trademarks, used here only to identify the
> watch this face imitates. No Xeric logo or artwork is reproduced — the
> watchface ships no image or font resources at all, and every element is drawn
> from primitives at runtime. See [NOTICE](NOTICE).

Both hands share a single pivot on the left edge of the dial and sweep the same
108 degree arc: the short hand crosses a twelve hour scale, the long hand a
sixty minute scale, and each flies back to the top when it runs out of arc. The
Xeric logo is not reproduced; the space it occupies on the real watch holds a
complication instead.

CloudPebble project: <https://cloudpebble.repebble.com/ide/project/24194>

## Why C and not Alloy

This began in Alloy and had to be rewritten. Alloy compiles a project's
JavaScript as a **mod**, which runs inside a host XS machine it does not get to
size, and the resulting heap is too small for this dial plus two
complications - it builds cleanly and then aborts at startup with
`xsPlatform.c:125: fxAbort memory full`.

Three things were tried and none of them work:

- **Optimising under it.** Colours packed into integers, the colourway table
  flattened into one `Uint32Array`, day and month names packed into two strings,
  per-redraw allocations hoisted. Still aborted.
- **A `"creation"` block in the manifest.** Ignored, because a mod cannot
  configure its host. The build succeeds and nothing changes.
- **`ModdableCreationRecord` in `mdbl.c`.** It carries `recordSize`, `flags` and
  `fxBuildFFI`, and nothing that sizes memory. Eight candidate field names were
  put to the compiler in one build and all were rejected.

The build log's memory report shows about 127 KB of RAM free on Emery. That is
real, but Alloy cannot reach it. C can, and it also reads health, heart rate and
`clock_is_24h_style()` directly rather than through Alloy's FFI bridge.

## Layout

Geometry is written in 200x228 design units and scaled to the screen in
`dial_layout`, so the numbers below are readable directly in `dial.c`.

| Element | Radius from pivot |
| --- | --- |
| Guilloche | 18, 25, 32, 39, 46, 53, 60, 67, 74 |
| Dial face / chapter band inner | 78 |
| Hour hand length | 86 |
| Hour numerals | 89 |
| Hour batons | 102 to 108 |
| Chapter band outer | 112 |
| Minute ticks | 111 to 119 / 124 / 128 |
| Minute hand length | 118 |

These radii were measured off the product photography rather than estimated: a
polar grid centred on the pivot, read against the 2400px dial shots, and scaled
by the hour numerals' own radius. The band, batons and numerals all land within
a few units of the real watch.

The guilloche lines are not rings. The real dial is a cushion, not a disc, so
each line arcs around the pivot on the right and then breaks into a straight
run out to the left edge of the face rather than closing on itself. Nine lines
seven units apart is the practical ceiling before 1px strokes start interfering
with each other.

Nothing is drawn at the screen border. The dial bleeds to the edge so the face
sits flush with the watch's own bezel instead of inside a painted one.

Because the hands only ever sweep 36 to 144 degrees, the left of the dial is
permanently clear. The two complications sit in the corners *outside* the face
entirely - above y=36 and below y=192 - where nothing else is drawn, so they
never sit on top of the guilloche.

Each reading is set in the largest of Gothic 28/24/18/14 Bold that fits the
66 unit slot, so a short value like `72%` fills its corner as fully as a long
one like `Wed 24`.

On Emery the minute scale is set in Gothic 18 Bold; the twelve hour numerals
cannot be. They land 14 pixels apart on the arc and an 18 point digit inks about
13 of those, so the ring keeps Gothic 14 Bold. Widening the arc to the 118
degrees the real dial uses buys about a pixel, and moving the numerals out far
enough to earn the space pushes the minute scale off the screen. The 144 px
screens step down again — see [Small screens](#small-screens).

## Complications

Either slot can show Time, Date, Battery, Steps, Heart Rate, Weather or
nothing, chosen in the settings page.

- **Time** follows the watch's own 12/24 hour setting. No am/pm marker: it will
  not fit, and an analogue dial does not distinguish morning from evening
  either.
- **Date** offers eight formats, all short enough for the slot. This is separate
  from the round date aperture on the dial, which has its own toggle.
- **Steps** abbreviate above 999, so 7240 reads as `7.2k`.
- **Heart Rate** only samples while it is on screen, once a minute.
- **Weather** is the one reading the watch cannot source itself. The phone
  finds it and pushes the temperature over AppMessage. Shows `--` until the
  first reading arrives.

  With no location typed, it comes from the Pebble app's own weather: the
  `weather/location` plugin source, served by whichever weather plugin the user
  prefers. `preferences/weather_location` says which of the app's saved places
  is the current location, and only that one is used. The reading names its own
  unit and is converted to the one chosen in the settings.

  [Open-Meteo](https://open-meteo.com), which needs no API key or account, is
  used instead for a typed location, and whenever the app cannot answer: before
  Pebble app 2.0.0, without permission, with no current location among its
  places, or after ten seconds of silence. The phone's JS console says which
  source was used and why.

  **Weather Location** is blank by default, which uses the phone's own location.
  Set it to a place name, a US ZIP code, or a `lat,lon` pair to pin the reading
  somewhere else - handy if the phone's location is off, or to watch the weather
  where you are headed. Names go through Open-Meteo's geocoder, whose answer is
  cached against the exact text that produced it, so each place is looked up
  once. Coordinates skip the geocoder entirely, and a set location means the GPS
  is never woken at all.

Two dial elements have their own toggles: the round **date aperture**, and the
**minute highlight**, which marks the current minute on the scale and prints its
value. No mechanical watch does the latter, so it is off by default.

## Colourways

Eight palettes from the real range: Prism, Purple, Mint, Gold Black, Blue,
Two-tone Gold Silver, Salmon and All Silver. Prism is the only one with the
rainbow minute scale. Every channel is 00/55/AA/FF, exactly the Pebble
64-colour gamut, so `GColorFromHEX` maps them without dithering.

Colours were sampled from the product photography with percentile filtering, to
get past the vignetting that makes a dial read darker at its edges than it is.
Two palettes deliberately depart from the measurement, and say so at the entry:
All Silver's dial is really a mid grey, and both gold dials measure closer to
champagne than to gold.

Emery is colour e-paper and renders considerably more muted than an LCD - pure
white reads as light grey. Contrast relationships hold, so legibility is
unaffected, but do not expect the saturation the hex values suggest.

## Black and white

Aplite, diorite and flint are 1-bit. There is no mid tone, so `colorway_find`
collapses each palette to one of two full-contrast pairs — light-on-dark or
dark-on-light — chosen by the luminance of its own dial. Prism, Gold Black and
Blue stay dark; Mint, Two-tone, Salmon and All Silver stay light. The choice is
weighted for green rather than a flat channel sum, which is what puts Purple on
the dark side where it belongs.

Two dial elements have no monochrome equivalent and are dropped rather than
faked:

- The **guilloche** is omitted. It exists only as a mid tone against the dial,
  and at full contrast nine hard lines five pixels apart stop being texture and
  start being stripes that outshout the hands.
- The **chapter band** keeps the dial's own tone instead of being filled. The
  ring is read from its batons and numerals alone. Filled to full contrast it
  merged with the minute ticks immediately outside it — the only other bright
  thing on the face — and the two together read as one ragged blob rather than
  as a ring and a scale.

What is left is sparser than the colour dials, and deliberately so: on one bit
the face reads as an instrument rather than as a texture.

Aplite has no health sensor, so Steps and Heart Rate read `--` there. Diorite
and flint have both and behave as Emery does; basalt has step counting but no
heart rate monitor.

## Small screens

The 144×168 platforms draw the design at 0.72. Radii scale cleanly, but two
things do not and are handled in `dial_layout`:

- **Type.** System fonts come in fixed sizes, so the dial drops a rung: the
  minute scale goes to Gothic 14, only every third hour numeral is printed —
  the batons carry the rest, which is how a small dial is laid out anyway — and
  the complication ladder starts at 24 rather than 28. The date aperture is
  widened past its scaled size, because the disc shrinks and the two digits
  inside it do not — and the date itself is centred against its *measured*
  height rather than an assumed one, or the digits ride high in the window once
  the dial drops a font size.
- **The 6.** Pulling the aperture in to 108 units to clear the `30` label
  brings it within reach of the hour numeral at 89, so on these screens the `6`
  is left off rather than drawn half covered — the same choice the minute scale
  already makes for a printed label under the live read-out. Emery's aperture
  sits at 118 and clears the numeral by three pixels, so it prints all twelve.
  The hour being read is otherwise always drawn, stride or not.
- **Stroke widths.** `graphics_context_set_stroke_width` honours only odd
  widths — an even value is stored but drawn a pixel narrower — so scaled
  widths are rounded up through `odd_width`. The hour hand's widths are derived
  from the minute hand's rather than scaled independently: 11 and 9 both land
  on 7 at 0.72, and the minute hand reading as the wider of the two is the
  whole point of the pair.

## Files

| File | |
| --- | --- |
| `src/c/main.c` | Lifecycle, settings, health, AppMessage |
| `src/c/dial.c` | All drawing |
| `src/c/colorways.c` | The eight palettes |
| `src/c/widgets.c` | Complication text |
| `src/pkjs/config.js` | Clay settings page |
| `src/pkjs/index.js` | Weather: the Pebble app's, or Open-Meteo |
| `test/weather.test.cjs` | Tests for the above; run `node --test` |
| `store/` | Appstore assets: colourway screenshots and the two listing icons |

CloudPebble keeps the platform list, message keys, capabilities and the
`@rebble/clay` dependency in its Settings and Dependencies panes rather than in
a file, so those must be changed there.
