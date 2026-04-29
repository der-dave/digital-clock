// settings.cpp

#include <Preferences.h>
#include "settings.h"

static Preferences prefs;

void settingsSetup() {
  Serial.println("settings.cpp - settingsSetup()");
  // "uhr" = Namespace, false = read/write
  prefs.begin("uhr", false);

  // Beim ersten Start Default setzen
  if (!prefs.isKey("brightness")) {
    prefs.putUChar("brightness", DEFAULT_BRIGHTNESS);
    Serial.println("Preferences initialisiert mit Defaults");
  }
}

uint8_t loadBrightness() {
  return constrain(prefs.getUChar("brightness", DEFAULT_BRIGHTNESS), 0, 7);
}

void saveBrightness(uint8_t value) {
  value = constrain(value, 0, 7);
  if (prefs.getUChar("brightness", DEFAULT_BRIGHTNESS) != value) {
    prefs.putUChar("brightness", value);
  }
}