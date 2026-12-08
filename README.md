# sticky-app-thermo

Room climate for the seed OS on the Seeed reTerminal Sticky: temperature and
humidity from the on-board SHT40 with the day's minimum and maximum, and the
time. A live screen that redraws every minute instead of the sleep screen.

Build with [sticky-sdk](https://github.com/fennsorenn/sticky-sdk) next to this
directory: `make` (German) or `make APP_LANG=en`, `make install SLOT=n`,
`make test` for the unit tests. Releases (tags `v*`) carry both language builds
and a `manifest.json` for the device's app installer (Settings > Apps > Get apps).
