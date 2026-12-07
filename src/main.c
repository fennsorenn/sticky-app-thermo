/* Thermometer app for the seed OS: room temperature and humidity from the
 * Sticky's SHT40 sensor, the time and date, and today's minimum/maximum.
 *
 * A live screen (api->set_live): while it is open the Sticky does not show its
 * sleep screen; it sleeps with this screen on the panel and wakes every minute
 * to read the sensor and redraw. Reading right after a wake also keeps the
 * board's own warmth (the sensor sits next to the ESP32) out of the reading.
 *
 * The bottom 50 px stay free: the OS draws a lock there while the screen sleeps.
 *
 * Input: Action or a tap reads the sensor again.
 */
#include <stddef.h>
#include <sticky_api.h>
#include <sticky_ui.h>

#include "strings.h"
#include "thermo_core.h"
#include "icon.h"

static const sticky_api_t* g_api;
static th_range_t g_range;
static int32_t g_c, g_h; /* last reading, hundredths */
static int g_ok;         /* last reading succeeded */

static uint32_t local_now(void) {
  const uint32_t t = g_api->time_now();
  return t ? t + (uint32_t)g_api->utc_offset(t) : 0;
}

static void read_sensor(void) {
  g_ok = g_api->climate(&g_c, &g_h) == 0;
  const uint32_t l = local_now();
  if (g_ok && l && th_add(&g_range, l / 86400u, g_c, g_h)) g_api->kv_set("range", &g_range, sizeof g_range);
}

static void schedule(void) {
  const uint32_t t = g_api->time_now();
  /* time_now has whole seconds: a little past the minute */
  g_api->set_tick(t ? 60000u - (t % 60u) * 1000u + 300u : 60000u);
}

/* ---- drawing ---- */

static void cat_hhmm(char* b, int cap, int32_t hour, int32_t minute) {
  sui_cat_pad(b, cap, hour, 2);
  sui_cat(b, cap, ":");
  sui_cat_pad(b, cap, minute, 2);
}

/* Seven-segment digits and ':' (h = digit height), centred on cx. */
static int32_t big_width(const char* s, int32_t h) {
  int32_t w = 0;
  for (; *s; s++) w += (*s == ':' ? h / 4 : h / 2) + h / 12;
  return w - h / 12;
}
static void big_text(int32_t x, int32_t y, int32_t h, const char* s) {
  for (; *s; s++) {
    if (*s == ':') {
      const int32_t d = h / 10;
      sui_fill(x + (h / 4 - d) / 2, y + h * 3 / 10 - d / 2, d, d, 1);
      sui_fill(x + (h / 4 - d) / 2, y + h * 7 / 10 - d / 2, d, d, 1);
      x += h / 4 + h / 12;
    } else {
      sui_number(x, y, h, *s - '0', 1);
      x += h / 2 + h / 12;
    }
  }
}

/* "21,4" as big digits with a square decimal point, unit text top right. */
static void big_value(int32_t cx, int32_t y, int32_t h, int32_t tenths, int with_decimal, const char* unit) {
  const int neg = tenths < 0;
  const int32_t mag = neg ? -tenths : tenths;
  const int32_t whole = with_decimal ? mag / 10 : mag;
  const int32_t gap = h / 12, dot = h / 8;
  const int32_t unit_w = g_api->text_width(STICKY_FONT_LARGE, unit, STICKY_TEXT_BOLD);
  int32_t w = sui_number_width(h, whole) + (neg ? h / 3 + gap : 0) + gap + unit_w;
  if (with_decimal) w += gap + dot + gap + h / 2;
  int32_t x = cx - w / 2;
  if (neg) {
    sui_fill(x, y + h / 2 - h / 20, h / 3, h / 10, 1);
    x += h / 3 + gap;
  }
  x += sui_number(x, y, h, whole, 1) + gap;
  if (with_decimal) {
    sui_fill(x, y + h - dot, dot, dot, 1);
    x += dot + gap;
    sui_number(x, y, h, mag % 10, 1);
    x += h / 2 + gap;
  }
  sui_text(STICKY_FONT_LARGE, x, y, unit, STICKY_TEXT_BOLD);
}

static void cat_tenths(char* b, int cap, int32_t centi) {
  const int32_t t = th_tenths(centi);
  if (t < 0) sui_cat(b, cap, "-");
  const int32_t m = t < 0 ? -t : t;
  sui_cat_int(b, cap, m / 10);
  sui_cat(b, cap, S_DECIMAL);
  sui_cat_int(b, cap, m % 10);
}

static void thermo_draw(void) {
  sui_begin(g_api, NULL);
  g_api->clear();
  const int32_t w = sui_width(), h = sui_height();
  char b[96];

  /* time and date */
  const uint32_t l = local_now();
  if (l) {
    sui_date_t d;
    sui_date(l, &d);
    b[0] = 0;
    cat_hhmm(b, sizeof b, d.hour, d.minute);
    big_text(w / 2 - big_width(b, 90) / 2, 36, 90, b);
    b[0] = 0;
    sui_cat(b, sizeof b, S_WDAY_LONG[d.wday]);
    sui_cat(b, sizeof b, ", ");
#if DATE_DAY_FIRST
    sui_cat_int(b, sizeof b, d.day);
    sui_cat(b, sizeof b, ". ");
    sui_cat(b, sizeof b, S_MONTH[d.month - 1]);
#else
    sui_cat(b, sizeof b, S_MONTH[d.month - 1]);
    sui_cat(b, sizeof b, " ");
    sui_cat_int(b, sizeof b, d.day);
#endif
    sui_text_centered(STICKY_FONT_MEDIUM, w / 2, 146, b, 0);
  } else {
    sui_text_centered(STICKY_FONT_LARGE, w / 2, 80, S_NO_TIME, STICKY_TEXT_BOLD);
  }
  sui_fill(24, 196, w - 48, 2, 1);

  if (!g_ok) {
    sui_text_centered(STICKY_FONT_LARGE, w / 2, h / 2, S_NO_SENSOR, STICKY_TEXT_BOLD);
    return;
  }

  /* temperature */
  sui_text_centered(STICKY_FONT_MEDIUM, w / 2, 222, S_TEMP, 0);
  big_value(w / 2, 270, 170, th_tenths(g_c), 1, "°C");

  /* humidity */
  sui_text_centered(STICKY_FONT_MEDIUM, w / 2, 478, S_HUMIDITY, 0);
  big_value(w / 2, 524, 120, th_whole(g_h), 0, "%");
  const int comfort = th_comfort(g_h);
  sui_text_centered(STICKY_FONT_MEDIUM, w / 2, 662, comfort == TH_DRY ? S_DRY : comfort == TH_HUMID ? S_HUMID : S_COMFY,
                    comfort == TH_OK ? 0 : STICKY_TEXT_BOLD);

  /* today's range */
  if (g_range.day && l && g_range.day == l / 86400u) {
    sui_fill(24, h - 118, w - 48, 1, 1);
    b[0] = 0;
    sui_cat(b, sizeof b, S_TODAY);
    sui_cat(b, sizeof b, ": ");
    cat_tenths(b, sizeof b, g_range.tmin);
    sui_cat(b, sizeof b, " - ");
    cat_tenths(b, sizeof b, g_range.tmax);
    sui_cat(b, sizeof b, " °C   ");
    sui_cat_int(b, sizeof b, th_whole(g_range.hmin));
    sui_cat(b, sizeof b, " - ");
    sui_cat_int(b, sizeof b, th_whole(g_range.hmax));
    sui_cat(b, sizeof b, " %");
    sui_text_centered(STICKY_FONT_NORMAL, w / 2, h - 96, b, 0);
  }
}

/* ---- app callbacks ---- */

static int thermo_start(void) {
  if (g_api->kv_get("range", &g_range, sizeof g_range) != (int32_t)sizeof g_range) g_range.day = 0;
  return 0;
}

static void thermo_resume(void) {
  g_api->set_live(1);
  read_sensor();
  schedule();
  g_api->request_redraw(STICKY_REDRAW_FAST);
}

static void thermo_event(const sticky_event_t* ev) {
  if (ev->type == STICKY_EV_TICK || ev->type == STICKY_EV_TAP ||
      (ev->type == STICKY_EV_BUTTON && ev->code == STICKY_BTN_ACTION)) {
    read_sensor();
    schedule();
    /* a full refresh once an hour clears e-ink ghosting */
    const uint32_t l = local_now();
    g_api->request_redraw(ev->type == STICKY_EV_TICK && l && l / 60u % 60u == 0 ? STICKY_REDRAW_FULL
                                                                                 : STICKY_REDRAW_FAST);
  }
}

static const sticky_app_t g_app = {
    .api_version = STICKY_API_VERSION,
    .name = S_APP_NAME,
    .on_start = thermo_start,
    .on_resume = thermo_resume,
    .on_event = thermo_event,
    .on_draw = thermo_draw,
    .icon = kIcon,
};

STICKY_APP_ENTRY {
  g_api = api;
  if (api->version < 1 || api->size < offsetof(sticky_api_t, set_alarm) + sizeof(api->set_alarm)) return 0;
  return &g_app;
}
