// services/ota.h
// OTA-Update Service: prüft GitHub Releases auf neue Firmware
// Wird nach NTP-Sync aufgerufen wenn WLAN noch verbunden

#pragma once

void otaSetup();   // Version im Serial ausgeben
void otaCheck();   // Versions-Check + optionaler Download mit 30s Countdown
