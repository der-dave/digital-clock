// services/settings.cpp
// Persistente Einstellungen via Preferences (NVS-Flash)
// Verwendet eigenen Namespace "uhr" – kein Konflikt mit WiFiManager

#include <Preferences.h>
#include "../../config.h"
#include "settings.h"

static Preferences prefs;

void settingsSetup() {
  prefs.begin("uhr", false);  // Namespace "uhr", read/write

  if (!prefs.isKey("brightness")) {
    prefs.putUChar("brightness", DEFAULT_BRIGHTNESS);
    Serial.println("settingsSetup() – Defaults geschrieben");
  } else {
    Serial.printf("settingsSetup() – Helligkeit geladen: %d\n",
                  prefs.getUChar("brightness", DEFAULT_BRIGHTNESS));
  }
}

uint8_t loadBrightness() {
  return constrain(
    prefs.getUChar("brightness", DEFAULT_BRIGHTNESS), 0, 7
  );
}

void saveBrightness(uint8_t value) {
  value = constrain(value, 0, 7);
  if (prefs.getUChar("brightness", DEFAULT_BRIGHTNESS) != value) {
    prefs.putUChar("brightness", value);
    Serial.printf("saveBrightness() – gespeichert: %d\n", value);
  }
}
