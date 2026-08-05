#include "colorways.h"

#include <string.h>

const uint32_t RAINBOW[RAINBOW_COUNT] = {
  0xFF0000, 0xFF5500, 0xFFAA00, 0xFFFF00, 0xAAFF00,
  0x00FF00, 0x00FFAA, 0x00AAFF, 0x0055FF, 0x5500FF,
  0xAA00FF, 0xFF00FF, 0xFF00AA
};

const Colorway COLORWAYS[COLORWAY_COUNT] = {
  { .id = "prism",                                   // black dial, rainbow scale
    .dial_outer = 0x000000, .dial = 0x000000, .ring = 0x555555,
    .band = 0x000000, .hour_num = 0xFFFFFF, .baton = 0xFFFFFF,
    .scale = 0xAAAAAA, .scale_text = 0xAAAAAA, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .pivot_fill = 0xAAAAAA, .pivot_edge = 0x000000,
    .date_ring = 0x00AAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAAAA, .case_color = 0xAAAAAA, .rainbow = true },

  { .id = "purple",
    .dial_outer = 0x000000, .dial = 0x550055, .ring = 0xAA00AA,
    .band = 0x550055, .hour_num = 0xFFFFFF, .baton = 0xFFFFFF,
    .scale = 0xAAAAAA, .scale_text = 0xAAAAAA, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .pivot_fill = 0xAAAAAA, .pivot_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAAAA, .case_color = 0xAAAAAA, .rainbow = false },

  { .id = "mint",                                    // white ring, red minute hand
    .dial_outer = 0x00AAAA, .dial = 0x55AAAA, .ring = 0x00AAAA,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0xFF0000,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFF0000, .min_edge = 0x000000,
    .pivot_fill = 0xFFFFFF, .pivot_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .case_color = 0xFFFFFF, .rainbow = false },

  { .id = "goldblack",                               // gold ring on black
    .dial_outer = 0x000000, .dial = 0x000000, .ring = 0x555555,
    .band = 0xFFAA00, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0xAAAA00, .scale_text = 0xAAAA00, .highlight = 0xFFAA00,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .pivot_fill = 0xFFAA00, .pivot_edge = 0x000000,
    .date_ring = 0xAAAA00, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xAAAA00, .case_color = 0xFFAA00, .rainbow = false },

  { .id = "blue",
    .dial_outer = 0x0000AA, .dial = 0x0055AA, .ring = 0x0000AA,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0xFFFFFF, .scale_text = 0xAAAAFF, .highlight = 0xFFFFFF,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0xFFFFFF, .min_edge = 0x000000,
    .pivot_fill = 0xFFFFFF, .pivot_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0xFFFFFF, .case_color = 0xFFFFFF, .rainbow = false },

  { .id = "twotone",                                 // silver dial, gold ring
    .dial_outer = 0xAAAAAA, .dial = 0xFFFFFF, .ring = 0xAAAAAA,
    .band = 0xAAAA00, .hour_num = 0x000000, .baton = 0xFFAA00,
    .scale = 0x555555, .scale_text = 0x555555, .highlight = 0x000000,
    .hour_fill = 0x555555, .hour_edge = 0x000000,
    .min_fill = 0x555555, .min_edge = 0x000000,
    .pivot_fill = 0xAAAA00, .pivot_edge = 0x000000,
    .date_ring = 0xAAAA00, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x555555, .case_color = 0xFFAA00, .rainbow = false },

  { .id = "coral",                                   // salmon dial, teal hand
    .dial_outer = 0xAA5555, .dial = 0xFF5555, .ring = 0xAA5555,
    .band = 0xFFFFFF, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x000000, .scale_text = 0x000000, .highlight = 0x00AAAA,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0x00AAAA, .min_edge = 0x000000,
    .pivot_fill = 0xFFFFFF, .pivot_edge = 0x000000,
    .date_ring = 0xAAAAAA, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .case_color = 0xFFFFFF, .rainbow = false },

  { .id = "silver",
    .dial_outer = 0xAAAAAA, .dial = 0xFFFFFF, .ring = 0xAAAAAA,
    .band = 0xAAAAAA, .hour_num = 0x000000, .baton = 0x555555,
    .scale = 0x000000, .scale_text = 0x555555, .highlight = 0x000000,
    .hour_fill = 0xFFFFFF, .hour_edge = 0x000000,
    .min_fill = 0x000000, .min_edge = 0xFFFFFF,
    .pivot_fill = 0x555555, .pivot_edge = 0x000000,
    .date_ring = 0x555555, .date_face = 0xFFFFFF, .date_text = 0x000000,
    .info = 0x000000, .case_color = 0xFFFFFF, .rainbow = false }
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
