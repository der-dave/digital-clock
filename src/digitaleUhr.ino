
#include <Arduino.h>
#include "globals.h"
#include "pushbutton.h"
#include "display.h"
#include "clock.h"
#include "settings.h"
#include "wifi.h"

/*
#define CLK 14 // D5
#define DIO 16 // D0

TM1637Display display(CLK, DIO);
*/

//RTC_DS3231 rtc;

/*
// ===== Zustände =====
enum Mode {
  MODE_CLOCK,
  MODE_MENU,
  MODE_BRIGHTNESS,
  MODE_SET_HOUR,
  MODE_SET_MINUTE
};

Mode currentMode = MODE_CLOCK;

// ===== Zeit =====
uint8_t hours, minutes;
uint8_t editHours, editMinutes;

// ===== Anzeige =====
volatile bool colonState = false;
volatile bool updateDisplay = false;
volatile bool readRTC = true;

// ===== Menü =====
uint8_t menuIndex = 0;

// ===== Helligkeit =====
uint8_t brightness = 5;

// ===== Button Handling =====
bool lastMenuState = HIGH;
bool lastSetState = HIGH;

// ===== Interrupt =====
void onSecondTick() {
  colonState = !colonState;
  updateDisplay = true;
}

// ===== Button Helper =====
bool isPressed(uint8_t pin, bool &lastState) {
  bool current = digitalRead(pin);
  if (lastState == HIGH && current == LOW) {
    delay(20); // debounce
    lastState = current;
    return true;
  }
  lastState = current;
  return false;
}

*/

// ===== Setup =====
void setup() {
  Serial.begin(9600);

  settingsSetup();
  displaySetup();
  wifiSetup();
  clockSetup();
  pushButtonSetup();
}

/*
// ===== Anzeige Helfer =====
void showTime() {
  display.showNumberDecEx(
    hours * 100 + minutes,
    colonState ? 0b01000000 : 0,
    true
  );
}

void showBrightness() {
  display.showNumberDec(brightness, false);
}

void showMenu() {
  if (menuIndex == 0) {
    uint8_t data[] = { 0x74, 0x79, 0x38, 0x38 };  // "h E L L" = Helligkeit
    display.setSegments(data);
  } else {
    uint8_t data[] = { 0x3e, 0x74, 0x50, 0x00 };  // "U h r " = Uhrzeit
    display.setSegments(data);
  }
}
*/

// ===== Loop =====
void loop() {

  pushButtonLoop();
  displayLoop();
  clockLoop();
  wifiLoop();         // prüft alle 24h ob Sync nötig
}