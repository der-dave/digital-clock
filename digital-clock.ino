// digitaleUhr.ino
// WILHELM 1 – Digitale Uhr
// Idee: 2026 David Mohrig – der-dave.com
// Umsetzung: 2026 David Mohrig + Claude AI

#include <Arduino.h>
#include "globals.h"
#include "src/hal/display.h"
#include "src/hal/input.h"
#include "src/services/clock.h"
#include "src/services/settings.h"
#include "src/services/wifi.h"
#include "src/services/ota.h"
#include "src/services/boot.h"


void setup() {
  Serial.begin(115200);
  delay(500);   // ✅ kurz warten bis Serial bereit – sonst geht erste Ausgabe verloren
  Serial.println("\n\n=== WILHELM 1 – digitaleUhr ===");
  Serial.printf("Firmware: v%s\n", FIRMWARE_VERSION);

  settingsSetup();  // 1. Preferences öffnen (kein EEPROM-Konflikt)
  clockSetup();     // 2. RTC initialisieren
  displaySetup();   // 3. Display + gespeicherte Helligkeit
  bootSplash();     // 4. Begrüßung – Display gehört uns allein
  inputSetup();     // 5. Buttons registrieren
  wifiSetup();      // 6. WLAN verbinden + NTP-Sync (oder Portal öffnen)
  otaSetup();       // 7. OTA-Version loggen + ggf. Update anbieten
  
  Serial.println("=== Setup abgeschlossen ===");
}

void loop() {
  wifiLoop();     // wm.process() bis Sync done, danach no-op
  inputLoop();    // Button-Events verarbeiten
  displayLoop();  // Menü-Update + Timeout
  clockLoop();    // RTC pollen → onRtcTick() bei Sekundenwechsel
}
