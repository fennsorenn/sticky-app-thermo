# App UI (`src/main.c`)

## Screen

One screen: time and date at the top; temperature (one decimal, °C); humidity (%) with a
comfort hint (dry / comfortable / humid); today's min/max for both at the bottom (when
the stored range is for today). "No sensor" replaces the values when `climate` fails.

## Input

- Tap or Action: read the sensor again and redraw.

## Updates

Minute tick (`set_tick`, just past the minute) reads the sensor and redraws: fast refresh,
full refresh on the hour.
