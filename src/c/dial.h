// Draws the Timeline Retrograde dial.

#pragma once

#include <pebble.h>

#include "colorways.h"
#include "widgets.h"

typedef struct {
  const Colorway *cw;
  struct tm *now;
  bool show_date;
  bool show_minute_highlight;
  bool connected;
  const char *top_text;      // upper left slot
  const char *bottom_text;   // lower left slot
  bool top_highlight;        // accent instead of info, for a charging battery
  bool bottom_highlight;
} DialState;

// Call on window load and whenever bounds change.
void dial_layout(GRect bounds);

void dial_draw(GContext *ctx, GRect bounds, const DialState *state);
