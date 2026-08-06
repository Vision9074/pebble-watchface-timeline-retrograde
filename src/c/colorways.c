#include "colorways.h"

#include <string.h>

const uint32_t RAINBOW[RAINBOW_COUNT] = {
  0xFF0000, 0xFF5500, 0xFFAA00, 0xFFFF00, 0xAAFF00,
  0x00FF00, 0x00FFAA, 0x00AAFF, 0x0055FF, 0x5500FF,
  0xAA00FF, 0xFF00FF, 0xFF00AA
};

// Colorways ordered to match the settings page.
//
// .ring is the guilloche line colour. It sits a clear step from .dial on every
// face; a hairline any closer disappears at this size.
const Colorway COLORWAYS[COLORWAY_COUNT] = {
  { .id = "prism",                                   // Prism
    .dial_outer = 0x000000, .dial = 0x000000, .ring = 0x555555,
    .band = 0x555555, .hour_num = 0xFFFFFF, .baton = 0xFFFFFF,
    .scale = 0xFFFFFF, .scale_text = 0xAAAAAA, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0x00AAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAAAA, .rainbow = true },

  // Cushion lighter than the surround; the range's most reflective guilloche.
  // Measures a muted orchid, not a saturated magenta.
  { .id = "purple",                                  // Purple
    .dial_outer = 0x550055, .dial = 0xAA55AA, .ring = 0x550055,
    .band = 0x550055, .hour_num = 0xFFFFFF, .baton = 0xFFFFFF,
    .scale = 0xFFFFFF, .scale_text = 0xFFFFFF, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAAAA, .rainbow = false },

  { .id = "mint",                                    // Mint
    .dial_outer = 0x55AAAA, .dial = 0x55AAAA, .ring = 0x005555,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0xFF0000,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFF0000, .min_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .rainbow = false },

  { .id = "goldblack",                               // Gold Black
    .dial_outer = 0x000000, .dial = 0x000000, .ring = 0x555555,
    .band = 0xFFAA00, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0xAAAA00, .scale_text = 0xAAAA00, .highlight = 0xFFAA00,
    // Gold hour hand; the one model with a gold case.
    .hour_fill = 0xFFAA00, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0xAAAA00, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAA00, .rainbow = false },

  // One tone inside and outside the ring, and deeper than it photographs;
  // that depth is what keeps the white minute scale readable over it.
  { .id = "blue",                                    // Blue
    .dial_outer = 0x0055AA, .dial = 0x0055AA, .ring = 0x00AAFF,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0xFFFFFF, .scale_text = 0xFFFFFF, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    // White border, not black; dark blue edged in black on a blue face is a
    // smudge, and the border is what keeps the hand legible.
    .min_fill = 0x0000AA, .min_edge = 0xFFFFFF,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xFFFFFF, .rainbow = false },

  { .id = "twotone",                                 // Two-tone Gold Silver
    .dial_outer = 0xFFFFFF, .dial = 0xFFFFFF, .ring = 0x555555,
    // Batons dark; gold on the gold band would not show.
    .band = 0xFFAA00, .hour_num = 0x000000, .baton = 0x555555,
    // Labels black; a mid tone disappears on this near white surround.
    .scale = 0x555555, .scale_text = 0x000000, .highlight = 0x000000,
    // The two tones: gold hour hand, steel minute hand.
    .hour_fill = 0xFFAA00, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0xFFAA00, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .rainbow = false },

  { .id = "salmon",                                  // Salmon
    .dial_outer = 0xFF5555, .dial = 0xFF5555, .ring = 0xAA0000,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0x00AAAA,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0x00AAAA, .min_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .rainbow = false },

  // Mid grey dial rendered white to hold contrast against black markings.
  { .id = "silver",                                  // All Silver
    .dial_outer = 0xFFFFFF, .dial = 0xFFFFFF, .ring = 0x555555,
    .band = 0xAAAAAA, .hour_num = 0x000000, .baton = 0x000000,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0x000000,
    // Dark minute hand over a steel hour; white on white shows only an outline.
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0x555555, .min_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .rainbow = false }
};

const Colorway *colorway_find(const char *id) {
  if (id) {
    for (int i = 0; i < COLORWAY_COUNT; i++) {
      if (strcmp(COLORWAYS[i].id, id) == 0)
        return &COLORWAYS[i];
    }
  }
  return &COLORWAYS[0];
}
