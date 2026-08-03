// services/clock.cpp
// Uhr-Service: RTC-Polling, Sekundenanzeige, Doppelpunkt-Toggle

#include <Arduino.h>
#include "../../globals.h"
#include "clock.h"

// ── RTC-Tick: wird jede Sekunde von RTC::update() aufgerufen ─────────────────
void onRtcTick() {
  // Nur im Uhrmodus anzeigen – Menü rendert selbst
  if (menu.getState() != MenuState::CLOCK) return;

  static bool colonState = true;
  colonState = !colonState;

  uint8_t h = rtc.getHour();
  uint8_t m = rtc.getMinute();

  //Serial.printf("[RTC] %02d:%02d colon=%d\n", h, m, colonState);
  showTime(display, h, m, colonState);
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void clockSetup() {
  rtc.begin();
  Serial.printf("clockSetup() – RTC %02d:%02d:%02d, OSF=%d\n",
              rtc.getHour(), rtc.getMinute(), rtc.getSecond(),
              rtc.oscillatorOk());
}

// ── Loop ──────────────────────────────────────────────────────────────────────
void clockLoop() {
  rtc.update();   // prüft Sekundenwechsel per Polling → ruft onRtcTick() auf
}
