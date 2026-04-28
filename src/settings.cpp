// settings.cpp

#include <EEPROM.h>
#include "settings.h"

void settingsSetup() {
  EEPROM.begin(512);

  // Beim ersten Start ist EEPROM uninitalisiert (0xFF überall)
  // Magic-Byte prüfen → wenn fehlt, Defaults schreiben
  if (EEPROM.read(EEPROM_MAGIC_ADDR) != EEPROM_MAGIC_VAL) {
    EEPROM.write(EEPROM_ADDR_BRIGHTNESS, 5);  // Default: Helligkeit 5
    EEPROM.write(EEPROM_MAGIC_ADDR, EEPROM_MAGIC_VAL);
    EEPROM.commit();
    Serial.println("EEPROM initialisiert mit Defaults");
  }
}

uint8_t loadBrightness() {
  uint8_t val = EEPROM.read(EEPROM_ADDR_BRIGHTNESS);
  return constrain(val, 0, 7);  // DS3231 erlaubt 0–7
}

void saveBrightness(uint8_t value) {
  value = constrain(value, 0, 7);
  if (EEPROM.read(EEPROM_ADDR_BRIGHTNESS) != value) {  // nur schreiben wenn nötig
    EEPROM.write(EEPROM_ADDR_BRIGHTNESS, value);
    EEPROM.commit();  // ← beim ESP8266 Pflicht! Sonst geht nichts ins Flash
  }
}