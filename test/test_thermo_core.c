/* Host tests for the thermometer core: make test */
#include <stdio.h>

#include "thermo_core.h"

static int failures;
#define CHECK(c)                                                   \
  do {                                                             \
    if (!(c)) {                                                    \
      printf("%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #c); \
      failures++;                                                  \
    }                                                              \
  } while (0)

int main(void) {
  th_range_t r = {0};
  CHECK(th_add(&r, 20000, 2137, 4560) == 1);
  CHECK(r.tmin == 2137 && r.tmax == 2137 && r.hmin == 4560 && r.hmax == 4560);
  CHECK(th_add(&r, 20000, 2137, 4560) == 0); /* nothing new */
  CHECK(th_add(&r, 20000, 1980, 4700) == 1);
  CHECK(r.tmin == 1980 && r.tmax == 2137 && r.hmin == 4560 && r.hmax == 4700);
  CHECK(th_add(&r, 20001, 2200, 4000) == 1); /* next day starts over */
  CHECK(r.day == 20001 && r.tmin == 2200 && r.tmax == 2200 && r.hmin == 4000);

  CHECK(th_tenths(2137) == 214);
  CHECK(th_tenths(2134) == 213);
  CHECK(th_tenths(-2137) == -214);
  CHECK(th_tenths(-4) == 0);
  CHECK(th_whole(4560) == 46);
  CHECK(th_whole(4549) == 45);
  CHECK(th_whole(-150) == -2);

  CHECK(th_comfort(3400) == TH_DRY);
  CHECK(th_comfort(4500) == TH_OK);
  CHECK(th_comfort(6100) == TH_HUMID);

  if (failures) return printf("%d failed\n", failures), 1;
  printf("thermo_core: all tests passed\n");
  return 0;
}
