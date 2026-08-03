// services/wifi.cpp
// WiFi-Service: non-blocking WiFiManager + NTP-Sync

#include <ESP8266WiFi.h>
#include <time.h>
#include "../../globals.h"
#include "../../config.h"
#include "wifi.h"
#include "ota.h"

static bool          _wifiDone     = false;   // ehemals _syncDone
static bool          _portalActive = false;
static unsigned long _portalStart  = 0;

// ── Portal-Callback ───────────────────────────────────────────────────────────
static void onPortalStart(WiFiManager*) {
  Serial.println("wifiSetup() – Portal gestartet");
  showLabel(display, "CFG ");
}

// ── Verbindung steht: Zeit holen, Hook aufrufen, WLAN aus ──────────────────
static void handleConnected() {
  Serial.println("WLAN verbunden – starte NTP-Sync");
  _portalActive = false;
  wifiSyncNTP();
  //if (_onConnected) _onConnected();
  otaCheck();
  wifiShutdown();
  _wifiDone = true;
}

// ── Kein WLAN zustande gekommen: mit RTC-Zeit weiterlaufen ─────────────────
static void handleNoWifi() {
  Serial.println("wifiLoop() – Portal-Timeout, weiter mit RTC-Zeit");
  _portalActive = false;

  if (wm.getConfigPortalActive()) wm.stopConfigPortal();
  wifiShutdown();
  _wifiDone = true;

  // "CFG" vom Display räumen – sonst bleibt es bis zum nächsten Tick stehen
  showTime(display, rtc.getHour(), rtc.getMinute(), true);
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void wifiSetup() {
  WiFi.mode(WIFI_STA);                      // explizit STA – kein STA+AP Default

  wm.setConfigPortalBlocking(false);        // non-blocking wie Beispiel-Sketch
  wm.setConfigPortalTimeout(WIFI_TIMEOUT_S);
  wm.setAPClientCheck(false);               // verbundes Endgerät kann nicht endlos WLAN am Leben halten
  wm.setAPCallback(onPortalStart);

  showLabel(display, "conn");

  if (wm.autoConnect(WIFI_AP_NAME)) {
    // Gespeicherte Credentials gefunden und verbunden
    //Serial.println("wifiSetup() – verbunden, starte NTP-Sync");
    //wifiSyncNTP();      // sync uhrzeit
    //otaCheck();         // solange WLAN noch verbunden ist
    //wifiShutdown();     // erst jetzt trennen
    //_syncDone = true;
    handleConnected();
  } else {
    // Kein WLAN gespeichert → Portal läuft, wifiLoop() übernimmt
    Serial.println("wifiSetup() – Portal läuft");
    _portalActive = true;
    _portalStart  = millis();         // eigener Timer als Rückfallebene
  }
}

// ── NTP-Sync ─────────────────────────────────────────────────────────────────
void wifiSyncNTP() {
  showLabel(display, "SYnC");
  Serial.println("wifiSyncNTP() – starte Sync...");

  configTzTime(NTP_TIMEZONE, NTP_SERVER);

  // Warten bis echter NTP-Timestamp (kein 1970-Dummy-Wert)
  uint8_t attempts = 0;
  time_t  now      = 0;
  while (now < NTP_MIN_TIMESTAMP && attempts < 40) {
    delay(500);
    time(&now);
    attempts++;
  }

  if (now >= NTP_MIN_TIMESTAMP) {
    struct tm timeInfo;
    localtime_r(&now, &timeInfo);  // UTC → lokale Zeit mit DST

    // Sanity-Check vor RTC-Schreiben
    if (timeInfo.tm_hour < 24 && timeInfo.tm_min < 60 && timeInfo.tm_sec < 60) {
      rtc.setTime(timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec);
      Serial.printf("wifiSyncNTP() – OK: %02d:%02d:%02d (DST: %s)\n",
                    timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec,
                    timeInfo.tm_isdst ? "ja" : "nein");
      showTime(display, timeInfo.tm_hour, timeInfo.tm_min, true);
    } else {
      Serial.printf("wifiSyncNTP() – ungültige Zeit: %02d:%02d:%02d – verworfen\n",
                    timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec);
      showLabel(display, "Err ");
      delay(2000);
    }
  } else {
    Serial.println("wifiSyncNTP() – Timeout, kein NTP-Server erreichbar");
    showLabel(display, "Err ");
    delay(2000);
  }
}

// ── WLAN nach dem Sync sauber abschalten ──────────────────────────────────────
void wifiShutdown() {
  WiFi.persistent(false);   // ab hier keine Flash-Schreibzugriffe mehr
  WiFi.disconnect(false);   // leert nur noch die RAM-Config
  WiFi.mode(WIFI_OFF);      // jetzt gefahrlos, da persistent == false
  WiFi.forceSleepBegin();
  delay(1);
  Serial.println("WLAN aus – Credentials bleiben erhalten");
}

// ── WLAN-Reset über Menü ─────────────────────────────────────────────────────
void wifiResetAndRestart() {
  showLabel(display, "rSEt");
  Serial.println("wifiResetAndRestart() – lösche Credentials");
  delay(1000);
  wm.resetSettings();
  delay(500);
  ESP.restart();
}

// ── Loop: Portal am Leben halten bis Sync erledigt ───────────────────────────
void wifiLoop() {
  if (_wifiDone) return;

  wm.process();   // Pflicht bei non-blocking Portal

  if (WiFi.status() == WL_CONNECTED) {
    handleConnected();
    return;
  }

  const unsigned long limit = (unsigned long)WIFI_TIMEOUT_S * 1000UL + 5000UL;
  if (_portalActive && millis() - _portalStart > limit) {
    handleNoWifi();
  }
}
