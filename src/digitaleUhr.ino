
// WILHELM 1 - digitaleUhr / digital-clock
// Idee: 2026 David Mohrig - der-dave.com
// Umsetzung: 2026 David Mohrig + Claude AI

#include <Arduino.h>
#include "globals.h"
#include "pushbutton.h"
#include "display.h"
#include "clock.h"
#include "settings.h"
#include "wifi.h"

// ===== Setup =====
void setup() {
  Serial.begin(9600);
  Serial.println(".ino setup()");

  settingsSetup();
  displaySetup();
  wifiSetup();
  clockSetup();
  pushButtonSetup();
}

// ===== Loop =====
void loop() {
  
  wifiLoop();
  pushButtonLoop();
  displayLoop();
  clockLoop();
}