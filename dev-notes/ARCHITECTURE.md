# Architecture (app-thermo)

Native app for the seed OS (`../os`), built against `../sdk` (sticky_api v1 including
`climate`, `set_live`, `set_tick`, `utc_offset`) into a loadable ELF, installed to apps slot 4.

| Module | Files | Status |
| --- | --- | --- |
| Core: day min/max, rounding, comfort hint | `src/thermo_core.{h,c}`, `test/test_thermo_core.c` | implemented, host-tested |
| App UI: time, date, temperature, humidity, today's range | `src/main.c`, `src/strings.h` | implemented, mock-tested, not yet on hardware |
| Home icon (Lucide `thermometer`, license embedded) | `src/icon.h` (generated), `.icon = kIcon` | implemented (branch `feature/app-icons`); needs a host with API v2. Regenerate with `../sdk/tools/svg2icon.py` |

Key decisions:
- Live screen: the OS keeps this screen on the panel while sleeping and wakes every
  minute; the app reads the SHT40 at each tick and redraws (a full refresh on the hour).
- Reading right after a wake keeps the board's own warmth mostly out of the value; while
  the device stays awake the reading may creep up (not compensated).
- Today's min/max in kv "range"; written only when it changes.
