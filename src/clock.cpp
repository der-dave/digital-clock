
#include <Arduino.h>
#include "globals.h"
#include "lib/RTC.h"
#include "clock.h"

// Forward-Declaration, da rtc onTick braucht und onTick rtc braucht
void onRtcTick();

// ── RTC-Tick: jede Sekunde ────────────────────────────────────────────────────
void onRtcTick() {
  if (menu.getState() != MenuState::CLOCK) return;

  static bool colonState = true;
  colonState = !colonState;
  showTime(display, rtc.getHour(), rtc.getMinute(), colonState);
}

void clockSetup() {
  Serial.println("clock.cpp - clockSetup()");

  rtc.begin();
}

void clockLoop() {
  rtc.update();
}