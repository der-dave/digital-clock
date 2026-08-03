// globals.cpp
// Definitionen aller globalen Objekte
// Reihenfolge beachten: forward declarations nötig wegen gegenseitiger Abhängigkeiten

#include <WiFiManager.h>
#include "globals.h"
#include "src/hal/display.h"   // enterBrightness, showTemperature
#include "src/services/wifi.h" // wifiResetAndRestart
#include "src/services/clock.h"// onRtcTick

// ── Hardware-Objekte ──────────────────────────────────────────────────────────
TM1637Display display(PIN_TM_CLK, PIN_TM_DIO);
RTC           rtc(onRtcTick);
Button        btnMenu(PIN_BTN_MENU,  BTN_DEBOUNCE_MS, BTN_LONGPRESS_MS);
Button        btnEnter(PIN_BTN_ENTER, BTN_DEBOUNCE_MS, BTN_LONGPRESS_MS);
WiFiManager   wm;

// ── Menüeinträge ──────────────────────────────────────────────────────────────
MenuItem mainMenuItems[] = {
  { "HELLIGKEIT",   enterBrightness     },  // Helligkeit einstellen
  { "TEMPERATUR", showTemperature     },  // Temperatur anzeigen (\xB0 = °)
  { "RESET INTERNET CONFIG",   wifiResetAndRestart },  // WLAN zurücksetzen
};

constexpr uint8_t MENU_ITEM_COUNT =
  sizeof(mainMenuItems) / sizeof(mainMenuItems[0]);

// ── Menü ──────────────────────────────────────────────────────────────────────
Menu menu(
  mainMenuItems,
  MENU_ITEM_COUNT,
  &display,
  [](const char* label) { 
    //showLabel(display, label); 
    if (strlen(label) > 4) {
      // Leerzeichen als Puffer vorne und hinten
      char buf[48];
      snprintf(buf, sizeof(buf), "    %s    ", label);
      marquee.start(buf, 2);   // endlos bis Timeout
    } else {
      marquee.stop();
      showLabel(display, label);
    }
  },
  MENU_TIMEOUT_MS
);

// ── Marquee Laufschrift ───────────────────────────────────────────────────────
Marquee marquee(display, 300, 500);