// services/settings.h
// Persistente Einstellungen via Preferences (NVS)
// Kein EEPROM – kein Konflikt mit WiFiManager

#pragma once
#include <Arduino.h>

void    settingsSetup();
uint8_t loadBrightness();
void    saveBrightness(uint8_t value);
