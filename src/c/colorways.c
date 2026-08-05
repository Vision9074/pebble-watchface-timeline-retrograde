#include "colorways.h"

#include <string.h>

const uint32_t RAINBOW[RAINBOW_COUNT] = {
  0xFF0000, 0xFF5500, 0xFFAA00, 0xFFFF00, 0xAAFF00,
  0x00FF00, 0x00FFAA, 0x00AAFF, 0x0055FF, 0x5500FF,
  0xAA00FF, 0xFF00FF, 0xFF00AA
};

// .ring is the guilloche line colour, not a ring around anything. It is the
// signature of these dials, so on every face it sits a clear step away from
// .dial rather than one shade off it - a hairline that close to the face colour
// disappears entirely at this size.
const Colorway COLORWAYS[COLORWAY_COUNT] = {
  { .id = "prism",                                   // black dial, rainbow scale
    .dial_outer = 0x000000, .dial = 0x000000, .ring = 0x555555,
    .band = 0x555555, .hour_num = 0xFFFFFF, .baton = 0xFFFFFF,
    .scale = 0xFFFFFF, .scale_text = 0xAAAAAA, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0x00AAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAAAA, .rainbow = true },

  // Purple is the one dial whose cushion really is lighter than the surround -
  // its guilloche is the most reflective in the range, and it measures a muted
  // orchid rather than the magenta this used to be.
  { .id = "purple",
    .dial_outer = 0x550055, .dial = 0xAA55AA, .ring = 0x550055,
    .band = 0x550055, .hour_num = 0xFFFFFF, .baton = 0xFFFFFF,
    .scale = 0xFFFFFF, .scale_text = 0xFFFFFF, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAAAA, .rainbow = false },

  { .id = "mint",                                    // white ring, red minute hand
    .dial_outer = 0x55AAAA, .dial = 0x55AAAA, .ring = 0x005555,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0xFF0000,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFF0000, .min_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .rainbow = false },

  { .id = "goldblack",                               // gold ring on black
    .dial_outer = 0x000000, .dial = 0x000000, .ring = 0x555555,
    .band = 0xFFAA00, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0xAAAA00, .scale_text = 0xAAAA00, .highlight = 0xFFAA00,
    // Gold hour hand: this is the one model whose case is gold rather than
    // steel, and the hour hand follows the case on every dial in the range.
    .hour_fill = 0xFFAA00, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0xAAAA00, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAA00, .rainbow = false },

  // The blue dial measures the same tone inside and outside the chapter ring,
  // and darker than the electric blue this used to use - which also buys back
  // contrast under the white minute scale.
  { .id = "blue",
    .dial_outer = 0x0055AA, .dial = 0x0055AA, .ring = 0x00AAFF,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0xFFFFFF, .scale_text = 0xFFFFFF, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    // Blue minute hand, as on the real dial. It carries a white border rather
    // than a black one - dark blue edged in black on a blue face would be a
    // smudge, and the border is what keeps the hand legible.
    .min_fill = 0x0000AA, .min_edge = 0xFFFFFF,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xFFFFFF, .rainbow = false },

  { .id = "twotone",                                 // Two-tone Gold Silver
    .dial_outer = 0xFFFFFF, .dial = 0xFFFFFF, .ring = 0x555555,
    // Batons were gold on a gold band, which drew them invisible.
    .band = 0xFFAA00, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x555555, .scale_text = 0x000000, .highlight = 0x000000,
    // The two tones are the hands: a gold hour hand against a steel minute
    // hand, matching the gold chapter ring and the gold pivot cap.
    .hour_fill = 0xFFAA00, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .date_ring = 0xFFAA00, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .rainbow = false },

  { .id = "salmon",                                  // salmon dial, teal hand
    .dial_outer = 0xFF5555, .dial = 0xFF5555, .ring = 0xAA0000,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0x00AAAA,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0x00AAAA, .min_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .rainbow = false },

  // All Silver. The real dial is a mid grey, but every marking on it is black
  // and it is the one place faithfulness loses: at 0xAAAAAA the numerals all
  // but vanished on the watch even though they read acceptably in the emulator.
  // The dial stays white so nothing has to be drawn in a mid tone.
  { .id = "silver",
    .dial_outer = 0xFFFFFF, .dial = 0xFFFFFF, .ring = 0x555555,
    .band = 0xAAAAAA, .hour_num = 0x000000, .baton = 0x000000,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0x000000,
    // Dark minute hand over a steel hour hand, as photographed. A white minute
    // hand on a white dial would have shown as an outline and nothing else.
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
