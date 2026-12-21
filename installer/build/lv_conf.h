/**
 * lv_conf.h fuer den HANIMAT-Build (LVGL 8.3)
 *
 * Im Original-Repo ist include/ per .gitignore ausgeschlossen, daher wird diese
 * Datei beim Build nach <hanimat>/include/lv_conf.h kopiert.
 * Alles, was hier nicht gesetzt ist, nimmt LVGL aus seinen Standardwerten.
 */
#ifndef LV_CONF_H
#define LV_CONF_H

#include <stdint.h>

/* Farben: ILI9341, 16 Bit, Byte-Swap (siehe display.h: LV_COLOR_16_SWAP) */
#define LV_COLOR_DEPTH     16
#define LV_COLOR_16_SWAP   1

/* Speicher */
#define LV_MEM_CUSTOM      0
#define LV_MEM_SIZE        (32U * 1024U)

/* Tick ueber millis() – die Firmware ruft kein lv_tick_inc() auf */
#define LV_TICK_CUSTOM               1
#define LV_TICK_CUSTOM_INCLUDE       "Arduino.h"
#define LV_TICK_CUSTOM_SYS_TIME_EXPR (millis())

/* Schriften, die in display.h verwendet werden */
#define LV_FONT_MONTSERRAT_10  1
#define LV_FONT_MONTSERRAT_12  1
#define LV_FONT_MONTSERRAT_14  1
#define LV_FONT_MONTSERRAT_16  1
#define LV_FONT_MONTSERRAT_24  1
#define LV_FONT_MONTSERRAT_28  1
#define LV_FONT_MONTSERRAT_32  1
#define LV_FONT_DEFAULT        &lv_font_montserrat_14

/* Kein Logging / keine Asserts -> spart Flash */
#define LV_USE_LOG             0
#define LV_USE_ASSERT_NULL     0
#define LV_USE_ASSERT_MALLOC   0
#define LV_USE_PERF_MONITOR    0
#define LV_USE_MEM_MONITOR     0

/* Unbenutzte Extras aus */
#define LV_BUILD_EXAMPLES      0
#define LV_USE_DEMO_WIDGETS    0

#endif /* LV_CONF_H */
