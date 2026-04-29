// settings.h

#pragma once
#include <Arduino.h>

#define DEFAULT_BRIGHTNESS 5

void    settingsSetup();
uint8_t loadBrightness();
void    saveBrightness(uint8_t value);