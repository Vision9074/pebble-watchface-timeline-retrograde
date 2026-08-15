// Renders the Timeline Retrograde dial.
//
// Drawn entirely from primitives; the project ships no image or font resources.
// The Xeric mark is not drawn - a complication occupies its place. See NOTICE.
//
// Both hands share one pivot on the left edge and sweep the same 108 degree
// arc: the short hand crosses the 12 hour scale, the long hand the 60 minute
// scale, and each flies back to the top when it runs out of arc.
//
// Geometry is resolved once in dial_layout; only colours and readings change
// between redraws.

#include "dial.h"

// Degrees clockwise from twelve. Pebble measures trig angles the same way, so
// these pass through DEG_TO_TRIGANGLE unchanged.
#define ANG_START 36
#define ANG_SPAN 108

// Radii from the pivot, in design units. Proportions measured off product
// photographs; band, batons and numerals land within a few units of the watch.
#define U_PIVOT_X 32
#define U_BAND_IN 78
#define U_BAND_OUT 112
#define U_HOURNUM 89
#define U_BATON_IN 102
#define U_BATON_OUT 108
#define U_TICK_IN 111
#define U_TICK_1 119
#define U_TICK_5 124
#define U_TICK_10 128
// The hour hand reaches the numerals rather than stopping at the ring's inner
// edge. The active numeral is drawn after the hands, so the tip runs under it.
#define U_HOUR_LEN 86
#define U_MIN_LEN 118
#define U_HUB 9

// Densest spacing that avoids aliasing; the real guilloche is finer still. Runs
// from behind the hub out to the ring's inner edge, with no margin at either
// end.
static const int RING_UNITS[] = { 74, 67, 60, 53, 46, 39, 32, 25, 18 };
#define RING_COUNT 9

// Hub caps, outermost first: minute border, minute body, hour border, hour
// body. Scaled independently rather than stepped down from one radius - see
// dial_layout.
static const int HUB_UNITS[] = { 9, 7, 5, 3 };
#define HUB_COUNT 4

static const char *HOUR_LABELS[] = { "12", "1", "2", "3", "4", "5", "6",
                                     "7", "8", "9", "10", "11", "12" };

// Complications use the largest size that fits their slot, so a short reading
// like "72%" is set as large as "Wed 24". Pebble offers only fixed system
// sizes, so this ladder is the whole range available.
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
  int hour_len, min_len, hub;
  int rings[RING_COUNT];
  int hub_r[HUB_COUNT];

  // Stroke widths. Fixed pixel values would be half again too heavy on a 144 px
  // screen, so these scale with the dial and are forced odd - see odd_width.
  int baton_w, accent_w;
  int min_edge_w, min_fill_w, hour_edge_w, hour_fill_w;

  GPoint date_center;
  int date_r;

  int hair_x, hair_short_x, label_r;

  GPoint top_slot, bottom_slot;
  int slot_w;

  // 144x168 is three quarters of Emery on each axis, but the system fonts do
  // not scale with it. Anything sized in points rather than design units has to
  // be chosen from the bounds instead.
  bool small;
  int hour_stride;      // label every nth hour numeral
  int slot_font_first;  // first entry of the complication ladder that can fit

  GPoint bt_center;
  int bt_r;

  // All bold. Emery reads smaller and dimmer than the emulator suggests, and
  // regular weight numerals that pass on screen are hard work on the wrist.
  //
  // dial_bold sets the minute scale and the read-out, hour_bold the chapter
  // ring; separate sizes, see dial_layout.
  GFont dial_bold, hour_bold, big_bold;
  GFont slot_fonts[SLOT_FONT_COUNT];
} L;

static int scale_unit(int v, GRect bounds) {
  // The design is 200x228; keep the aspect by scaling on the tighter axis.
  const int by_w = v * bounds.size.w / 200;
  const int by_h = v * bounds.size.h / 228;
  return by_w < by_h ? by_w : by_h;
}

// graphics_context_set_stroke_width honours only odd widths - an even value is
// stored but drawn one pixel narrower. Scaled widths are rounded up to the next
// odd number so they never collapse into the width below.
static int odd_width(int w, int min) {
  if (w < min)
    w = min;
  return (w & 1) ? w : w + 1;
}

void dial_layout(GRect bounds) {
  L.pivot = GPoint(scale_unit(U_PIVOT_X, bounds), bounds.size.h / 2);
  // Emery draws the design at 1:1; the 144 px screens at 0.72, where the system
  // fonts and stroke widths no longer suit the dial around them.
  L.small = scale_unit(200, bounds) * 10 < 200 * 9;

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
  L.min_len = scale_unit(U_MIN_LEN, bounds);
  L.hub = scale_unit(U_HUB, bounds);

  for (int i = 0; i < RING_COUNT; i++)
    L.rings[i] = scale_unit(RING_UNITS[i], bounds);

  // Each cap scales on its own. Stepping down from L.hub by a fixed 2 units a
  // ring drove the innermost to radius 0 at 0.72, and a circle of radius 0
  // draws nothing - the hour hand lost its cap and showed the minute's colours.
  for (int i = 0; i < HUB_COUNT; i++) {
    L.hub_r[i] = scale_unit(HUB_UNITS[i], bounds);
    if (i && L.hub_r[i] >= L.hub_r[i - 1])
      L.hub_r[i] = L.hub_r[i - 1] - 1;
    if (L.hub_r[i] < 1)
      L.hub_r[i] = 1;
  }

  L.baton_w = odd_width(scale_unit(5, bounds), 3);
  L.accent_w = odd_width(scale_unit(3, bounds), 3);

  // The hour hand is derived from the minute hand rather than scaled on its
  // own: 11 and 9 both land on 7 at 0.72, which would leave the two hands the
  // same width. The minute hand reading as the wider of the two is the point.
  L.min_edge_w = odd_width(scale_unit(11, bounds), 7);
  L.min_fill_w = odd_width(scale_unit(7, bounds), 5);
  L.hour_edge_w = L.min_edge_w - 2;
  L.hour_fill_w = L.min_fill_w - 2;

  // Pulled in on a small screen: the labels do not shrink with the dial, so at
  // 144 the aperture and the 30 label collide where they merely touch on Emery.
  L.date_center = GPoint(L.pivot.x + scale_unit(L.small ? 108 : 118, bounds),
                         L.pivot.y);
  // Widened on a small screen for the same reason: the disc scales but Gothic
  // 14 does not, and two digits ink about 16 px against the 14 px disc a
  // straight scale of 15 would give.
  L.date_r = scale_unit(L.small ? 17 : 15, bounds);

  L.hair_x = bounds.size.w - scale_unit(26, bounds);
  L.hair_short_x = bounds.size.w - scale_unit(38, bounds);
  L.label_r = bounds.size.w - scale_unit(5, bounds);

  // Complication slots: the two corners outside the face, which carry no
  // graphics. The face spans y=36 to y=192 and the chapter ring starts at 36
  // degrees, out at x=78. Width capped at 66 to stay left of the 00 and 60
  // connectors and of the minute hand, which crosses these strips beyond x=100.
  L.top_slot = GPoint(scale_unit(37, bounds), scale_unit(20, bounds));
  L.bottom_slot = GPoint(scale_unit(37, bounds),
                         bounds.size.h - scale_unit(20, bounds));
  L.slot_w = scale_unit(66, bounds);

  // Disconnection mark: on the face, below the pivot, clear of both slots.
  L.bt_center = GPoint(scale_unit(28, bounds), L.pivot.y + scale_unit(45, bounds));
  L.bt_r = scale_unit(8, bounds);

  // 18 suits the minute scale on Emery, whose seven labels are 28 pixels apart
  // at the tightest. The hour ring cannot take it even there: twelve numerals
  // 14 pixels apart on the arc against 13 pixels of digit ink. Widening the arc
  // to the 118 degrees the real dial uses buys a pixel; moving the numerals out
  // far enough to earn the space puts the minute scale off screen.
  //
  // At 144 the scale drops to 14, where its labels have 20 pixels of pitch. The
  // hour ring is past saving at any size the SDK offers - the numerals land 10
  // pixels apart and a 14 point digit inks 10 - so only every third is printed
  // and the batons carry the rest, which is how a small dial is laid out
  // anyway. The hour being read is always drawn, stride or not.
  L.dial_bold = fonts_get_system_font(
      L.small ? FONT_KEY_GOTHIC_14_BOLD : FONT_KEY_GOTHIC_18_BOLD);
  L.hour_bold = fonts_get_system_font(FONT_KEY_GOTHIC_14_BOLD);
  L.big_bold = fonts_get_system_font(
      L.small ? FONT_KEY_GOTHIC_14_BOLD : FONT_KEY_GOTHIC_18_BOLD);
  L.hour_stride = L.small ? 3 : 1;
  L.slot_font_first = L.small ? 1 : 0;   // Gothic 28 overpowers a 144 wide face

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

// Pebble draws from the top of the box, so the caller's y is treated as the
// visual centre and the box nudged up by roughly the cap height.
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

// The date aperture overlays the scale around the half hour; a connector that
// would run under it starts at the aperture edge instead.
static int hair_start(int x, int y) {
  if (abs(y - L.date_center.y) < L.date_r + 2) {
    const int edge = L.date_center.x + L.date_r + 2;
    return x > edge ? x : edge;
  }
  return x;
}

// Hour numerals are set in a 22x16 box; these are its half extents.
#define HOURNUM_HALF_W 11
#define HOURNUM_HALF_H 8

// The aperture is opaque, so a numeral it reaches is left off rather than drawn
// half covered - the same choice the minute scale makes for its printed labels.
//
// Only the 144 px screens lose one. There the aperture is pulled in to 108
// units to clear the 30 label, which brings it within reach of the 6 at 89;
// on Emery it sits at 118 and the two are three pixels clear.
static bool numeral_clear_of_date(GPoint c, bool show_date) {
  if (!show_date)
    return true;
  return abs(c.x - L.date_center.x) >= L.date_r + HOURNUM_HALF_W ||
         abs(c.y - L.date_center.y) >= L.date_r + HOURNUM_HALF_H;
}

// Hands are plain rectangles: a bordered baton of one width from hub to tip,
// no taper. A stroked line of width n is a rectangle along its length, so the
// border is the wider stroke and the body the narrower one over it.
//
// Both carry a lume stripe inset down the centre, cream on every model.
#define HAND_LUME 0xFFFFFF
#define LUME_FROM 45   // percent of the hand's length
#define LUME_TO 90

static void draw_hand(GContext *ctx, int32_t angle, int len,
                      GColor edge, GColor fill, int edge_w, int fill_w) {
  const GPoint base = polar(angle, L.hub);
  const GPoint tip = polar(angle, len);

  graphics_context_set_stroke_color(ctx, edge);
  graphics_context_set_stroke_width(ctx, edge_w);
  graphics_draw_line(ctx, base, tip);

  graphics_context_set_stroke_color(ctx, fill);
  graphics_context_set_stroke_width(ctx, fill_w);
  graphics_draw_line(ctx, base, tip);

  // Drawn only where it reads as lume: on a coloured or dark hand. On steel
  // the real stripe shows by finish, not colour; forcing it here either
  // vanishes or, drawn dark, splits the hand in two.
  if (fill_w >= 5 && fill.r + fill.g + fill.b < 7) {   // 2 bit channels, 0-9
    int w = odd_width(fill_w - 4, 1);
    if (w > 3) w = 3;                           // never more than half the hand
    graphics_context_set_stroke_color(ctx, hex(HAND_LUME));
    graphics_context_set_stroke_width(ctx, w);
    graphics_draw_line(ctx, polar(angle, L.hub + (len - L.hub) * LUME_FROM / 100),
                            polar(angle, L.hub + (len - L.hub) * LUME_TO / 100));
  }
}

// Draws a reading at the largest size that fits its slot.
static void draw_widget(GContext *ctx, const char *s, GColor color, GPoint slot) {
  if (!s || s[0] == '\0')
    return;

  graphics_context_set_text_color(ctx, color);

  for (int i = L.slot_font_first; i < SLOT_FONT_COUNT; i++) {
    const GSize size = graphics_text_layout_get_content_size(
        s, L.slot_fonts[i], GRect(0, 0, 200, 60),
        GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter);

    // Smallest size is used whether it fits or not.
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

  // Background, chapter band, cushion face and guilloche.
  graphics_context_set_fill_color(ctx, hex(cw->dial_outer));
  graphics_fill_rect(ctx, bounds, 0, GCornerNone);

  graphics_context_set_fill_color(ctx, hex(cw->band));
  graphics_fill_radial(ctx,
      GRect(L.pivot.x - L.band_out, L.pivot.y - L.band_out,
            L.band_out * 2, L.band_out * 2),
      GOvalScaleModeFitCircle, L.band_out - L.band_in,
      DEG_TO_TRIGANGLE(ANG_START), DEG_TO_TRIGANGLE(ANG_START + ANG_SPAN));

  // The face is a cushion, not a disc: a semicircle about the pivot, squared
  // off to the left edge. The guilloche runs straight out that way, so a plain
  // circle would leave those lines finishing on the surround.
  graphics_context_set_fill_color(ctx, hex(cw->dial));
  graphics_fill_circle(ctx, L.pivot, L.band_in);
  graphics_fill_rect(ctx,
      GRect(0, L.pivot.y - L.band_in, L.pivot.x, L.band_in * 2), 0, GCornerNone);

#if defined(PBL_COLOR)
  // Not rings: each line arcs about the pivot on the right, then runs straight
  // out to the left edge rather than closing on itself.
  //
  // Omitted on black and white. The guilloche only exists as a mid tone against
  // the dial, and there is no mid tone to draw it in - at full contrast nine
  // hard lines 5 px apart are stripes, and they outshout the hands.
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
#endif

  // Hour batons and numerals. The active hour is drawn last, after the hands,
  // so the minute hand can never hide the hour being read.
  graphics_context_set_stroke_color(ctx, hex(cw->baton));
  graphics_context_set_stroke_width(ctx, L.baton_w);
  for (int i = 0; i <= 12; i++) {
    const int32_t a = angle_at(i, 12);
    graphics_draw_line(ctx, polar(a, L.baton_in), polar(a, L.baton_out));
  }

  graphics_context_set_text_color(ctx, hex(cw->hour_num));
  for (int i = 0; i <= 12; i++) {
    if (i == hour12 || i % L.hour_stride)
      continue;
    const GPoint c = polar(angle_at(i, 12), L.hournum);
    if (!numeral_clear_of_date(c, st->show_date))
      continue;
    text_centered(ctx, HOUR_LABELS[i], L.hour_bold, c,
                  HOURNUM_HALF_W * 2, HOURNUM_HALF_H * 2);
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

    // A printed label is suppressed only to make way for the live read-out.
    const bool clear_of_readout =
        !st->show_minute_highlight || abs(t.y - active.y) >= 20;

    if ((i % 2) == 0 && clear_of_readout) {
      snprintf(label, sizeof(label), "%02d", m);
      graphics_context_set_text_color(ctx, scale_text_at(cw, m));
      text_right(ctx, label, L.dial_bold, L.label_r, t.y, 18);
    }
  }

  if (st->show_date) {
    char day[3];
    snprintf(day, sizeof(day), "%d", st->now->tm_mday);
    graphics_context_set_fill_color(ctx, hex(cw->date_ring));
    graphics_fill_circle(ctx, L.date_center, L.date_r);
    graphics_context_set_fill_color(ctx, hex(cw->date_face));
    graphics_fill_circle(ctx, L.date_center, L.date_r - 3);
    // Measured, not assumed: a fixed height tuned for Gothic 18 leaves the
    // digits riding high in the window once the dial drops to Gothic 14.
    const GSize ds = graphics_text_layout_get_content_size(
        day, L.big_bold, GRect(0, 0, 60, 40),
        GTextOverflowModeTrailingEllipsis, GTextAlignmentCenter);
    graphics_context_set_text_color(ctx, hex(cw->date_text));
    text_centered(ctx, day, L.big_bold, L.date_center, L.date_r * 2, ds.h);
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
    graphics_context_set_stroke_width(ctx, L.accent_w);
    graphics_draw_line(ctx,
        GPoint(L.bt_center.x - d, L.bt_center.y - d),
        GPoint(L.bt_center.x + d, L.bt_center.y + d));
  }

  // Live minute read-out on its own connector, legible between the printed
  // labels. No mechanical watch does this, so it is optional; off, the dial
  // reads purely off the hand.
  if (st->show_minute_highlight) {
    const GColor active_color = highlight_at(cw, minutes);
    char active_label[4];
    snprintf(active_label, sizeof(active_label), "%02d", minutes);
    graphics_context_set_stroke_color(ctx, active_color);
    graphics_context_set_stroke_width(ctx, L.accent_w);
    graphics_draw_line(ctx,
        GPoint(hair_start(active.x, active.y), active.y),
        GPoint(L.hair_x, active.y));
    graphics_context_set_text_color(ctx, active_color);
    text_right(ctx, active_label, L.dial_bold, L.label_r, active.y, 18);
  }

  // Minute hand first, hour over it, as on the watch; the minute is the wider
  // of the two. Each carries its own hub cap in its own colours, the minute's
  // larger, so it reads as a ring around the hour's.
  draw_hand(ctx, min_angle, L.min_len, hex(cw->min_edge), hex(cw->min_fill),
            L.min_edge_w, L.min_fill_w);
  graphics_context_set_fill_color(ctx, hex(cw->min_edge));
  graphics_fill_circle(ctx, L.pivot, L.hub_r[0]);
  graphics_context_set_fill_color(ctx, hex(cw->min_fill));
  graphics_fill_circle(ctx, L.pivot, L.hub_r[1]);

  draw_hand(ctx, hour_angle, L.hour_len, hex(cw->hour_edge), hex(cw->hour_fill),
            L.hour_edge_w, L.hour_fill_w);
  graphics_context_set_fill_color(ctx, hex(cw->hour_edge));
  graphics_fill_circle(ctx, L.pivot, L.hub_r[2]);
  graphics_context_set_fill_color(ctx, hex(cw->hour_fill));
  graphics_fill_circle(ctx, L.pivot, L.hub_r[3]);

  const GPoint active_hour = polar(angle_at(hour12, 12), L.hournum);
  if (numeral_clear_of_date(active_hour, st->show_date)) {
    graphics_context_set_text_color(ctx, hex(cw->hour_num));
    text_centered(ctx, HOUR_LABELS[hour12], L.hour_bold, active_hour,
                  HOURNUM_HALF_W * 2, HOURNUM_HALF_H * 2);
  }

  // Dial bleeds to the screen border; no case edge is drawn.
}
