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
  const char *top_text;
  const char *bottom_text;
  bool top_highlight;
  bool bottom_highlight;
} DialState;

// Computes the layout for the given bounds. Call once on window load and again
// only if the bounds change.
void dial_layout(GRect bounds);

void dial_draw(GContext *ctx, GRect bounds, const DialState *state);
