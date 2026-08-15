// Palettes modelled on the Xeric Timeline Retrograde Automatic range.
//
// Names identify the Xeric model each palette is drawn from. Values were
// measured off product photographs and quantised to the Pebble display; they
// approximate the real watches rather than reproducing any Xeric
// specification. Entries that trade a measured colour for legibility say so.
// See NOTICE.
//
// Channels are restricted to 00/55/AA/FF, the Pebble 64-colour gamut, so
// GColorFromHEX maps them without dithering.

#pragma once

#include <pebble.h>

typedef struct {
  const char *id;
  uint32_t dial_outer;   // surround, outside the chapter ring
  uint32_t dial;         // cushion face, inside it
  uint32_t ring;         // guilloche lines on the cushion
  uint32_t band;         // chapter ring carrying the hour scale
  uint32_t hour_num;     // hour numerals on it
  uint32_t baton;        // applied markers at its outer edge
  uint32_t scale;        // minute ticks and their connectors
  uint32_t scale_text;   // printed minute labels
  uint32_t highlight;    // live minute read-out, and a charging battery
  uint32_t hour_fill;    // hour hand body
  uint32_t hour_edge;    // its border and hub cap
  uint32_t min_fill;     // minute hand body
  uint32_t min_edge;     // its border and hub cap
  uint32_t date_ring;    // surround of the date aperture
  uint32_t date_face;    // disc showing through it
  uint32_t date_text;    // the date itself
  uint32_t info;         // complications
  bool rainbow;          // Prism only; its minute scale runs the spectrum
} Colorway;

#define COLORWAY_COUNT 8
#define RAINBOW_COUNT 13

extern const Colorway COLORWAYS[COLORWAY_COUNT];
extern const uint32_t RAINBOW[RAINBOW_COUNT];

// Returns Prism for an unknown id. On a one bit display every palette resolves
// to a monochrome pair instead - see colorways.c.
const Colorway *colorway_find(const char *id);
