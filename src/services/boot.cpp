// services/boot.cpp
// Start-Sequenz – zeigt Gerätenamen und Firmware-Version als Laufschrift

#include <Arduino.h>
#include "../../globals.h"
#include "../../config.h"
#include "../hal/display.h"    // showMessage, showMessageAbortable
#include "boot.h"

void bootSplash() {
  if (BOOT_SPLASH_LOOPS == 0) return;
  Serial.printf("bootSplash() – \"%s\"\n", DEVICE_NAME);
  showMessage(DEVICE_NAME, BOOT_SPLASH_LOOPS);
}