/* Thermometer core: day minimum/maximum, rounding, comfort hint. Pure C, no
 * libc, no host calls, so it is tested on the PC. Values are in hundredths
 * (centi-degrees Celsius, centi-percent humidity), as api->climate gives them. */
#ifndef THERMO_CORE_H
#define THERMO_CORE_H

#include <stdint.h>

typedef struct {
  uint32_t day; /* local days since 1970; 0 = empty */
  int32_t tmin, tmax, hmin, hmax;
} th_range_t;

/* Adds a reading taken on local day `day`; a new day starts a new range.
 * Returns 1 if the range changed (worth saving). */
int th_add(th_range_t* r, uint32_t day, int32_t centi_c, int32_t centi_h);

/* Rounds hundredths to tenths: 2137 -> 214, -2137 -> -214 (half away from zero). */
int32_t th_tenths(int32_t centi);

/* Rounds hundredths to whole units: 4560 -> 46. */
int32_t th_whole(int32_t centi);

enum { TH_OK = 0, TH_DRY = 1, TH_HUMID = 2 };
/* Humidity hint: below 35 % dry, above 60 % humid (air the room). */
int th_comfort(int32_t centi_h);

#endif
