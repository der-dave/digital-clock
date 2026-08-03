// services/wifi.h
// WiFi-Service: Verbindung, NTP-Sync, Portal-Verwaltung

#pragma once

void wifiSetup();           // Einmalig in setup() – verbindet oder öffnet Portal
void wifiSyncNTP();         // NTP-Zeit holen und in DS3231 schreiben
void wifiLoop();            // wm.process() am Leben halten bis Sync done
void wifiResetAndRestart(); // WLAN-Daten löschen und neu starten
void wifiShutdown();        // WLAN nach dem Sync sauber abschalten
