// display.cpp – bereinigt

#include <Arduino.h>
#include "globals.h"
#include "displayHelper.h"
#include "display.h"
#include "settings.h"

void enterSetTime()    { showLabel(display, "SEt "); }

void showTemperature() {
  float temp = rtc.getTemperature();       // z.B. 23.75

  // Auf halbe Grad runden (DS3231 Auflösung = 0.25°C)
  int tempInt  = (int)temp;                // 23
  int tempFrac = ((int)(temp * 10)) % 10; // 7  (erste Nachkommastelle)

  // Darstellung: z.B. "23.7" → 4 Stellen mit Dezimalpunkt
  // showNumberDecEx: Wert, dots-Bitmask, leading_zero, length, pos
  // 0b00100000 = Dezimalpunkt nach Stelle 2 (0-indexed von links)
  int displayVal = tempInt * 10 + tempFrac; // 237
  display.showNumberDecEx(displayVal, 0b00100000, false, 4, 0);
  // → zeigt " 23.7" (linksbündig mit führenden Leerzeichen)         // [ ][ 2][ 3][.][ 7]   →   " 23.7"
}

static uint8_t currentBrightness = 5;  // Laufzeit-Wert

void enterBrightness() {
  currentBrightness = loadBrightness();  // aus EEPROM laden
  showBrightness();                      // aktuellen Wert anzeigen
}

void showBrightness() {
  display.setBrightness(currentBrightness);

  uint8_t segs[4];
  segs[0] = charToSeg('b');
  segs[1] = charToSeg('r');
  segs[2] = SEG_BLANK;
  segs[3] = charToSeg('0' + currentBrightness);

  display.setSegments(segs);  // 1. Übertragung: Helligkeit wird aktiv
  display.setSegments(segs);  // ✅ 2. Übertragung: mit neuer Helligkeit dargestellt
}

void brightnessUp() {
  currentBrightness = (currentBrightness < 7) ? currentBrightness + 1 : 0; // wrap
  showBrightness();
  saveBrightness(currentBrightness);  // sofort persistent speichern
}

void displaySetup() {
  Serial.println("display.cpp - displaySetup()");

  display.setBrightness(loadBrightness());  // use saved value vom eeprom
  // Initiale Uhrzeit anzeigen
  showTime(display, rtc.getHour(), rtc.getMinute(), true);
}

void displayLoop() {
  menu.update();
}