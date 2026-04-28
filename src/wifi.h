// wifi.h

#pragma once
#include <Arduino.h>

void wifiSetup();   // einmalig in setup() – prüft ob Credentials vorhanden
void wifiSyncNTP(); // NTP-Sync + danach WLAN trennen
void wifiLoop();    // prüft ob täglicher Sync fällig
void wifiResetAndRestart();   // Reset wifi config
void wifiDisconnect();        // disconnect wifi connection (after sync or connection problem (in this case try again after 1 hour))