// Palettes modelled on the Xeric Timeline Retrograde Automatic range.
//
// The names identify which Xeric model each palette is drawn from, so wearers
// can recognise the dial they are choosing. The colour values were sampled by
// eye and quantised to the Pebble display; they approximate the real watches
// rather than reproducing any Xeric specification. See NOTICE.
//
// Colours are written as 0xRRGGBB with every channel restricted to
// 00/55/AA/FF, which is exactly the Pebble 64-colour display's gamut, so
// GColorFromHEX maps them without dithering.

#pragma once

#include <pebble.h>

typedef struct {
  const char *id;
  uint32_t dial_outer;
  uint32_t dial;
  uint32_t ring;
  uint32_t band;
  uint32_t hour_num;
  uint32_t baton;
  uint32_t scale;
  uint32_t scale_text;
  uint32_t highlight;
  uint32_t hour_fill;
  uint32_t hour_edge;
  uint32_t min_fill;
  uint32_t min_edge;
  uint32_t pivot_fill;
  uint32_t pivot_edge;
  uint32_t date_ring;
  uint32_t date_face;
  uint32_t date_text;
  uint32_t info;
  uint32_t case_color;
  bool rainbow;          // true only for Prism, which has the rainbow scale
} Colorway;

#define COLORWAY_COUNT 8
#define RAINBOW_COUNT 13

extern const Colorway COLORWAYS[COLORWAY_COUNT];
extern const uint32_t RAINBOW[RAINBOW_COUNT];

// Falls back to Prism for an unknown id rather than failing.
const Colorway *colorway_find(const char *id);
