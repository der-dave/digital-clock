// settings.h

#pragma once
#include <Arduino.h>

// EEPROM-Adressen – hier zentral definiert, einfach erweiterbar
#define EEPROM_ADDR_BRIGHTNESS  0     // 1 Byte  (0–7)
#define EEPROM_MAGIC_ADDR       255   // weit weg von Adresse 0, gut lesbar
#define EEPROM_MAGIC_VAL        0xA5  // beliebiger Marker-Wert
// #define EEPROM_ADDR_IRGENDWAS 1    // nächste Einstellung kommt hierher

void     settingsSetup();
uint8_t  loadBrightness();
void     saveBrightness(uint8_t value);