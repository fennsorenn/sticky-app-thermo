#include "thermo_core.h"

int th_add(th_range_t* r, uint32_t day, int32_t c, int32_t h) {
  if (r->day != day) {
    r->day = day;
    r->tmin = r->tmax = c;
    r->hmin = r->hmax = h;
    return 1;
  }
  int changed = 0;
  if (c < r->tmin) r->tmin = c, changed = 1;
  if (c > r->tmax) r->tmax = c, changed = 1;
  if (h < r->hmin) r->hmin = h, changed = 1;
  if (h > r->hmax) r->hmax = h, changed = 1;
  return changed;
}

int32_t th_tenths(int32_t centi) { return centi >= 0 ? (centi + 5) / 10 : -((-centi + 5) / 10); }

int32_t th_whole(int32_t centi) { return centi >= 0 ? (centi + 50) / 100 : -((-centi + 50) / 100); }

int th_comfort(int32_t centi_h) {
  if (centi_h < 3500) return TH_DRY;
  if (centi_h > 6000) return TH_HUMID;
  return TH_OK;
}
