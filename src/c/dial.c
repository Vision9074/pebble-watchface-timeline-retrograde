// Renders the Timeline Retrograde dial.
//
// An interpretation of the Xeric Timeline Retrograde Automatic dial, not a copy
// of it: every element here is drawn from primitives, and the project ships no
// image or font resources at all. The Xeric logo is not drawn - a wearer-chosen
// complication occupies its place. See NOTICE.
//
// Both hands share one pivot on the left edge of the dial and sweep the same
// 108 degree arc: the short hand crosses the 12 hour scale, the long hand
// crosses the 60 minute scale, and each flies back to the top when it runs out
// of arc. The geometry is worked out once in dial_layout because only the
// colours and the readings change between redraws.

#include "dial.h"

// Degrees clockwise from twelve o'clock. Pebble measures trig angles the same
// way, so these go through DEG_TO_TRIGANGLE unchanged.
#define ANG_START 36
#define ANG_SPAN 108

// Radii and offsets, in the same 200x228 units the design was drawn in and
// scaled to the actual screen by dial_layout.
#define U_PIVOT_X 32
#define U_BAND_IN 78
#define U_BAND_OUT 112
#define U_HOURNUM 89
#define U_BATON_IN 102
#define U_BATON_OUT 108
#define U_TICK_IN 114
#define U_TICK_1 119
#define U_TICK_5 124
#define U_TICK_10 128
#define U_HOUR_LEN 80
#define U_HOUR_TIP 18
#define U_MIN_LEN 118
#define U_MIN_TIP 16
#define U_HUB 7

// Guilloche spacing. Six lines at 10 units apart rather than five at 12, which
// packs them closer to the density on the real dial.
static const int RING_UNITS[] = { 70, 60, 50, 40, 30, 20 };
#define RING_COUNT 6

static const char *HOUR_LABELS[] = { "12", "1", "2", "3", "4", "5", "6",
                                     "7", "8", "9", "10", "11", "12" };

// Complications take the largest of these that fits their slot, so a short
// reading like "72%" is set as large as a long one like "Wed 24" and every
// option fills the corner to the same extent. Pebble only offers fixed system
// sizes, so this ladder is the whole range of available scaling.
#define SLOT_FONT_COUNT 4
static const char *SLOT_FONT_KEYS[SLOT_FONT_COUNT] = {
  FONT_KEY_GOTHIC_28_BOLD,
  FONT_KEY_GOTHIC_24_BOLD,
  FONT_KEY_GOTHIC_18_BOLD,
  FONT_KEY_GOTHIC_14_BOLD
};

static struct {
  GPoint pivot;
  int band_in, band_out, hournum, baton_in, baton_out;
  int tick_in, tick_1, tick_5, tick_10;
  int hour_len, hour_tip, min_len, min_tip, hub;
  int rings[RING_COUNT];

  GPoint date_center;
  int date_r;

  int hair_x, hair_short_x, label_r;

  GPoint top_slot, bottom_slot;
  int slot_w;

  GPoint bt_center;
  int bt_r;

  // Everything is bold. Emery's panel is smaller and dimmer than the emulator
  // makes it look, and regular weight numerals that read fine on screen are
  // hard work on the wrist.
  GFont small_bold, big_bold;
  GFont slot_fonts[SLOT_FONT_COUNT];
} L;

static int scale_unit(int v, GRect bounds) {
  // The design is 200x228; keep the aspect by scaling on the tighter axis.
  const int by_w = v * bounds.size.w / 200;
  const int by_h = v * bounds.size.h / 228;
  return by_w < by_h ? by_w : by_h;
}

void dial_layout(GRect bounds) {
  L.pivot = GPoint(scale_unit(U_PIVOT_X, bounds), bounds.size.h / 2);

  L.band_in = scale_unit(U_BAND_IN, bounds);
  L.band_out = scale_unit(U_BAND_OUT, bounds);
  L.hournum = scale_unit(U_HOURNUM, bounds);
  L.baton_in = scale_unit(U_BATON_IN, bounds);
  L.baton_out = scale_unit(U_BATON_OUT, bounds);
  L.tick_in = scale_unit(U_TICK_IN, bounds);
  L.tick_1 = scale_unit(U_TICK_1, bounds);
  L.tick_5 = scale_unit(U_TICK_5, bounds);
  L.tick_10 = scale_unit(U_TICK_10, bounds);
  L.hour_len = scale_unit(U_HOUR_LEN, bounds);
  L.hour_tip = scale_unit(U_HOUR_TIP, bounds);
  L.min_len = scale_unit(U_MIN_LEN, bounds);
  L.min_tip = scale_unit(U_MIN_TIP, bounds);
  L.hub = scale_unit(U_HUB, bounds);

  for (int i = 0; i < RING_COUNT; i++)
    L.rings[i] = scale_unit(RING_UNITS[i], bounds);

  L.date_center = GPoint(L.pivot.x + scale_unit(118, bounds), L.pivot.y);
  L.date_r = scale_unit(15, bounds);

  L.hair_x = bounds.size.w - scale_unit(26, bounds);
  L.hair_short_x = bounds.size.w - scale_unit(38, bounds);
  L.label_r = bounds.size.w - scale_unit(5, bounds);

  // The complications go in the two corners that carry no graphics at all -
  // clear of the guilloche, above and below the dial face rather than on it.
  // The face reaches y = 36 at its highest and 192 at its lowest, leaving a
  // clear strip about 32 units deep at each end, and the chapter ring never
  // intrudes because it starts at 36 degrees, out at x = 78.
  //
  // Width is capped at 66 so the slots stay left of the 00 and 60 connectors
  // and of the minute hand, which crosses these strips only out at x = 100.
  L.top_slot = GPoint(scale_unit(37, bounds), scale_unit(20, bounds));
  L.bottom_slot = GPoint(scale_unit(37, bounds),
                         bounds.size.h - scale_unit(20, bounds));
  L.slot_w = scale_unit(66, bounds);

  // Moved onto the face, into the pocket the lower complication just left.
  L.bt_center = GPoint(scale_unit(28, bounds), L.pivot.y + scale_unit(45, bounds));
  L.bt_r = scale_unit(8, bounds);

  L.small_bold = fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD);
  L.big_bold = fonts_get_system_font(FONT_KEY_GOTHIC_18_BOLD);

  for (int i = 0; i < SLOT_FONT_COUNT; i++)
    L.slot_fonts[i] = fonts_get_system_font(SLOT_FONT_KEYS[i]);
}

static int32_t angle_at(int numerator, int denominator) {
  return DEG_TO_TRIGANGLE(ANG_START + (ANG_SPAN * numerator) / denominator);
}

// Same as angle_at but keeps the fractional part, for the hands.
static int32_t angle_frac(int numerator, int denominator) {
  return DEG_TO_TRIGANGLE(ANG_START) +
         (int32_t)(((int64_t)DEG_TO_TRIGANGLE(ANG_SPAN) * numerator) / denominator);
}

static GPoint polar(int32_t angle, int radius) {
  return GPoint(L.pivot.x + radius * sin_lookup(angle) / TRIG_MAX_RATIO,
                L.pivot.y - radius * cos_lookup(angle) / TRIG_MAX_RATIO);
}

static GColor hex(uint32_t rgb) {
  return GColorFromHEX(rgb);
}

// Pebble draws text from the top of the box, so the caller's y is treated as
// the visual centre and the box is nudged up by roughly the cap height.
static void text_centered(GContext *ctx, const char *s, GFont font,
                          GPoint center, int width, int height) {
  const GRect box = GRect(center.x - width / 2, center.y - height / 2 - 2,
                          width, height + 4);
  graphics_draw_text(ctx, s, font, box, GTextOverflowModeTrailingEllipsis,
                     GTextAlignmentCenter, NULL);
}

static void text_right(GContext *ctx, const char *s, GFont font,
                       int right_x, int center_y, int height) {
  const int width = 34;
  const GRect box = GRect(right_x - width, center_y - height / 2 - 2,
                          width, height + 4);
  graphics_draw_text(ctx, s, font, box, GTextOverflowModeTrailingEllipsis,
                     GTextAlignmentRight, NULL);
}

// The date aperture sits on top of the scale around the half hour, so any
// connector that would run underneath it starts at the aperture edge instead.
static int hair_start(int x, int y) {
  if (abs(y - L.date_center.y) < L.date_r + 2) {
    const int edge = L.date_center.x + L.date_r + 2;
    return x > edge ? x : edge;
  }
  return x;
}

static void draw_hand(GContext *ctx, int32_t angle, int len, int tip_len,
                      GColor edge, GColor fill,
                      int shaft_edge_w, int shaft_fill_w,
                      int tip_edge_w, int tip_fill_w) {
  const GPoint base = polar(angle, L.hub);
  const GPoint mid = polar(angle, len - tip_len);
  const GPoint tip = polar(angle, len);

  graphics_context_set_stroke_color(ctx, edge);
  graphics_context_set_stroke_width(ctx, shaft_edge_w);
  graphics_draw_line(ctx, base, tip);
  graphics_context_set_stroke_width(ctx, tip_edge_w);
  graphics_draw_line(ctx, mid, tip);

  graphics_context_set_stroke_color(ctx, fill);
  graphics_context_set_stroke_width(ctx, shaft_fill_w);
  graphics_draw_line(ctx, base, tip);
  graphics_context_set_stroke_width(ctx, tip_fill_w);
  graphics_draw_line(ctx, mid, tip);
}

// Sets the reading at the largest size that still fits the slot, so every
// complication fills its corner rather than leaving short values looking lost.
static void draw_widget(GContext *ctx, const char *s, GColor color, GPoint slot) {
  if (!s || s[0] == '\0')
    return;

  graphics_context_set_text_color(ctx, color);

  for (int i = 0; i < SLOT_FONT_COUNT; i++) {
    const GSize size = graphics_text_layout_get_content_size(
        s, L.slot_fonts[i], GRect(0, 0, 200, 60),
        GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter);

    // The smallest font is used whether it fits or not; there is nothing below
    // it, and a slightly wide reading beats no reading.
    if (size.w <= L.slot_w || i == SLOT_FONT_COUNT - 1) {
      text_centered(ctx, s, L.slot_fonts[i], slot, L.slot_w + 16, size.h);
      return;
    }
  }
}

static GColor scale_color_at(const Colorway *cw, int minute) {
  return cw->rainbow ? hex(RAINBOW[(minute + 2) / 5]) : hex(cw->scale);
}

static GColor scale_text_at(const Colorway *cw, int minute) {
  return cw->rainbow ? hex(RAINBOW[(minute + 2) / 5]) : hex(cw->scale_text);
}

static GColor highlight_at(const Colorway *cw, int minute) {
  return cw->rainbow ? hex(RAINBOW[(minute + 2) / 5]) : hex(cw->highlight);
}

void dial_draw(GContext *ctx, GRect bounds, const DialState *st) {
  const Colorway *cw = st->cw;
  const int minutes = st->now->tm_min;
  const int hour12 = st->now->tm_hour % 12;

  const int32_t hour_angle = angle_frac(hour12 * 60 + minutes, 12 * 60);
  const int32_t min_angle = angle_frac(minutes, 60);

  graphics_context_set_antialiased(ctx, true);

  // Background, chapter band, dial face and guilloche rings.
  graphics_context_set_fill_color(ctx, hex(cw->dial_outer));
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  graphics_context_set_fill_color(ctx, hex(cw->band));
  graphics_fill_radial(ctx,
      GRect(L.pivot.x - L.band_out, L.pivot.y - L.band_out,
            L.band_out * 2, L.band_out * 2),
      GOvalScaleModeFitCircle, L.band_out - L.band_in,
      DEG_TO_TRIGANGLE(ANG_START), DEG_TO_TRIGANGLE(ANG_START + ANG_SPAN));

  // The face is a cushion, not a disc: a semicircle around the pivot on the
  // right, squared off to the left edge. It has to match the guilloche, whose
  // lines run straight out that way - filled as a plain circle the face curves
  // away from them and they finish on the outer colour instead.
  graphics_context_set_fill_color(ctx, hex(cw->dial));
  graphics_fill_circle(ctx, L.pivot, L.band_in);
  graphics_fill_rect(ctx,
      GRect(0, L.pivot.y - L.band_in, L.pivot.x, L.band_in * 2), 0, GCornerNone);

  // Guilloche. The Xeric dial is a cushion, not a disc, so these are not rings:
  // each line curves around the pivot on the right, then breaks into a straight
  // run out to the left edge of the face instead of closing on itself.
  graphics_context_set_stroke_color(ctx, hex(cw->ring));
  graphics_context_set_stroke_width(ctx, 1);
  for (int i = 0; i < RING_COUNT; i++) {
    const int r = L.rings[i];
    graphics_draw_arc(ctx,
        GRect(L.pivot.x - r, L.pivot.y - r, r * 2, r * 2),
        GOvalScaleModeFitCircle, DEG_TO_TRIGANGLE(0), DEG_TO_TRIGANGLE(180));
    graphics_draw_line(ctx, GPoint(0, L.pivot.y - r), GPoint(L.pivot.x, L.pivot.y - r));
    graphics_draw_line(ctx, GPoint(0, L.pivot.y + r), GPoint(L.pivot.x, L.pivot.y + r));
  }

  // Hour batons and numerals. The active hour is drawn last, after the hands,
  // so the minute hand can never hide the hour being read.
  graphics_context_set_stroke_color(ctx, hex(cw->baton));
  graphics_context_set_stroke_width(ctx, 3);
  for (int i = 0; i <= 12; i++) {
    const int32_t a = angle_at(i, 12);
    graphics_draw_line(ctx, polar(a, L.baton_in), polar(a, L.baton_out));
  }

  graphics_context_set_text_color(ctx, hex(cw->hour_num));
  for (int i = 0; i <= 12; i++) {
    if (i == hour12)
      continue;
    const GPoint c = polar(angle_at(i, 12), L.hournum);
    text_centered(ctx, HOUR_LABELS[i], L.small_bold, c, 22, 16);
  }

  // Minute scale: a tick a minute, longer every five and ten.
  graphics_context_set_stroke_width(ctx, 1);
  for (int m = 0; m <= 60; m++) {
    const int32_t a = angle_at(m, 60);
    const int out = (m % 10) == 0 ? L.tick_10 : ((m % 5) == 0 ? L.tick_5 : L.tick_1);
    graphics_context_set_stroke_color(ctx, scale_color_at(cw, m));
    graphics_draw_line(ctx, polar(a, L.tick_in), polar(a, out));
  }

  // Connectors from the scale out to the printed labels.
  const GPoint active = polar(min_angle, L.tick_10);
  char label[4];
  for (int i = 0; i <= 12; i++) {
    const int m = i * 5;
    const GPoint t = polar(angle_at(m, 60), L.tick_10);
    const int x0 = hair_start(t.x, t.y);
    const int x1 = (i % 2) == 0 ? L.hair_x : L.hair_short_x;

    graphics_context_set_stroke_color(ctx, scale_color_at(cw, m));
    graphics_context_set_stroke_width(ctx, 1);
    graphics_draw_line(ctx, GPoint(x0, t.y), GPoint(x1, t.y));

    // A printed label is only suppressed to make way for the live read-out.
    // With the highlight off there is nothing to collide with, so all seven
    // stay put.
    const bool clear_of_readout =
        !st->show_minute_highlight || abs(t.y - active.y) >= 14;

    if ((i % 2) == 0 && clear_of_readout) {
      snprintf(label, sizeof(label), "%02d", m);
      graphics_context_set_text_color(ctx, scale_text_at(cw, m));
      text_right(ctx, label, L.small_bold, L.label_r, t.y, 16);
    }
  }

  if (st->show_date) {
    char day[3];
    snprintf(day, sizeof(day), "%d", st->now->tm_mday);
    graphics_context_set_fill_color(ctx, hex(cw->date_ring));
    graphics_fill_circle(ctx, L.date_center, L.date_r);
    graphics_context_set_fill_color(ctx, hex(cw->date_face));
    graphics_fill_circle(ctx, L.date_center, L.date_r - 3);
    graphics_context_set_text_color(ctx, hex(cw->date_text));
    text_centered(ctx, day, L.big_bold, L.date_center, L.date_r * 2, 20);
  }

  draw_widget(ctx, st->top_text,
              st->top_highlight ? hex(cw->highlight) : hex(cw->info), L.top_slot);
  draw_widget(ctx, st->bottom_text,
              st->bottom_highlight ? hex(cw->highlight) : hex(cw->info), L.bottom_slot);

  if (!st->connected) {
    graphics_context_set_fill_color(ctx, hex(cw->info));
    graphics_fill_circle(ctx, L.bt_center, L.bt_r);
    graphics_context_set_fill_color(ctx, hex(cw->dial));
    graphics_fill_circle(ctx, L.bt_center, L.bt_r - 2);
    const int d = (L.bt_r * 62) / 100;
    graphics_context_set_stroke_color(ctx, hex(cw->info));
    graphics_context_set_stroke_width(ctx, 3);
    graphics_draw_line(ctx,
        GPoint(L.bt_center.x - d, L.bt_center.y - d),
        GPoint(L.bt_center.x + d, L.bt_center.y + d));
  }

  // The active minute can keep its own connector and read-out so the exact
  // value is legible between the printed ten minute labels. No mechanical
  // watch does this, so it is optional; with it off the dial reads purely off
  // the hand, as the real one does.
  if (st->show_minute_highlight) {
    const GColor active_color = highlight_at(cw, minutes);
    char active_label[4];
    snprintf(active_label, sizeof(active_label), "%02d", minutes);
    graphics_context_set_stroke_color(ctx, active_color);
    graphics_context_set_stroke_width(ctx, 3);
    graphics_draw_line(ctx,
        GPoint(hair_start(active.x, active.y), active.y),
        GPoint(L.hair_x, active.y));
    graphics_context_set_text_color(ctx, active_color);
    text_right(ctx, active_label, L.small_bold, L.label_r, active.y, 16);
  }

  draw_hand(ctx, hour_angle, L.hour_len, L.hour_tip,
            hex(cw->hour_edge), hex(cw->hour_fill), 7, 3, 11, 7);
  draw_hand(ctx, min_angle, L.min_len, L.min_tip,
            hex(cw->min_edge), hex(cw->min_fill), 5, 3, 9, 5);

  graphics_context_set_fill_color(ctx, hex(cw->pivot_edge));
  graphics_fill_circle(ctx, L.pivot, L.hub);
  graphics_context_set_fill_color(ctx, hex(cw->pivot_fill));
  graphics_fill_circle(ctx, L.pivot, L.hub - 3);

  graphics_context_set_text_color(ctx, hex(cw->hour_num));
  text_centered(ctx, HOUR_LABELS[hour12], L.small_bold,
                polar(angle_at(hour12, 12), L.hournum), 22, 16);

  // No case edge is drawn: the dial runs to the screen border so the face sits
  // flush with the watch's own bezel rather than inside a painted one.
}
