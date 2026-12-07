/* UI strings, language chosen at build time (make APP_LANG=de|en). */
#ifndef THERMO_STRINGS_H
#define THERMO_STRINGS_H

#ifdef APP_LANG_DE
#define S_APP_NAME "Thermometer"
#define S_TEMP "Temperatur"
#define S_HUMIDITY "Luftfeuchte"
#define S_TODAY "Heute"
#define S_DRY "Trockene Luft"
#define S_HUMID "Feuchte Luft - lüften"
#define S_COMFY "Angenehm"
#define S_NO_SENSOR "Sensor nicht lesbar"
#define S_NO_TIME "Uhrzeit nicht gestellt"
#define S_NEED_OS "Dieses System ist zu alt für die Thermometer-App."
#define S_DECIMAL ","
static const char* const S_WDAY_LONG[7] = {"Montag", "Dienstag", "Mittwoch", "Donnerstag",
                                           "Freitag", "Samstag", "Sonntag"};
static const char* const S_MONTH[12] = {"Januar", "Februar", "März", "April", "Mai", "Juni", "Juli",
                                        "August", "September", "Oktober", "November", "Dezember"};
#define DATE_DAY_FIRST 1
#else
#define S_APP_NAME "Thermometer"
#define S_TEMP "Temperature"
#define S_HUMIDITY "Humidity"
#define S_TODAY "Today"
#define S_DRY "Dry air"
#define S_HUMID "Humid air - open a window"
#define S_COMFY "Comfortable"
#define S_NO_SENSOR "Cannot read the sensor"
#define S_NO_TIME "Clock not set"
#define S_NEED_OS "This system is too old for the thermometer app."
#define S_DECIMAL "."
static const char* const S_WDAY_LONG[7] = {"Monday", "Tuesday", "Wednesday", "Thursday",
                                           "Friday", "Saturday", "Sunday"};
static const char* const S_MONTH[12] = {"January", "February", "March", "April", "May", "June", "July",
                                        "August", "September", "October", "November", "December"};
#define DATE_DAY_FIRST 0
#endif

#endif
