// wifi.cpp

#include <ESP8266WiFi.h>
#include <time.h>
#include "wifi.h"
#include "globals.h"

#define NTP_SERVER     "pool.ntp.org"
#define NTP_TIMEZONE   "CET-1CEST,M3.5.0,M10.5.0/3"
#define WIFI_TIMEOUT_S 120

static bool _portalRunning = false;
static bool _syncDone      = false;

// ── Portal-Callback ───────────────────────────────────────────────────────────
void onPortalStart(WiFiManager*) {
  Serial.println("WiFiManager Portal gestartet");
  showLabel(display, "CFG ");
  _portalRunning = true;
}

// ── Setup ─────────────────────────────────────────────────────────────────────
void wifiSetup() {
  Serial.println("wifi.cpp - wifiSetup()");

  WiFi.mode(WIFI_STA);          // wie im funktionierenden Beispiel

  wm.setConfigPortalBlocking(false);  // non-blocking
  wm.setConfigPortalTimeout(WIFI_TIMEOUT_S);
  wm.setAPCallback(onPortalStart);

  showLabel(display, "conn");

  if (wm.autoConnect("WILHELM 1")) {
    Serial.println("WLAN verbunden – starte NTP-Sync");
    wifiSyncNTP();
    _syncDone = true;
  } else {
    Serial.println("Configportal running");
    // Portal läuft – wm.process() in wifiLoop() übernimmt ab jetzt
  }
}

// ── NTP-Sync ──────────────────────────────────────────────────────────────────
void wifiSyncNTP() {
  showLabel(display, "SYnC");
  Serial.println("NTP-Sync...");

  configTzTime(NTP_TIMEZONE, NTP_SERVER);

  uint8_t attempts = 0;
  time_t  now      = 0;
  while (now < 1700000000UL && attempts < 40) {
    delay(500);
    time(&now);
    attempts++;
  }

  if (now > 1700000000UL) {
    struct tm timeInfo;
    localtime_r(&now, &timeInfo);
    rtc.setTime(timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec);
    Serial.printf("NTP sync OK: %02d:%02d:%02d\n",
                  timeInfo.tm_hour, timeInfo.tm_min, timeInfo.tm_sec);
    showTime(display, timeInfo.tm_hour, timeInfo.tm_min, true);
  } else {
    Serial.println("NTP sync fehlgeschlagen");
    showLabel(display, "Err ");
    delay(2000);
  }

  // WLAN nach Sync abschalten
  WiFi.disconnect(false);
  WiFi.mode(WIFI_OFF);
  Serial.println("WLAN abgeschaltet");
}

// ── WLAN-Reset über Menü ──────────────────────────────────────────────────────
void wifiResetAndRestart() {
  showLabel(display, "rSEt");
  delay(1000);
  wm.resetSettings();
  Serial.println("WLAN-Daten gelöscht – starte neu");
  delay(500);
  ESP.restart();
}

// ── Loop ──────────────────────────────────────────────────────────────────────
void wifiLoop() {
  if (_syncDone) return;  // Sync bereits erledigt – nichts mehr zu tun

  wm.process();           // Portal am Leben halten (non-blocking)

  // Verbindung kam asynchron zustande (nach Portal-Konfiguration)?
  if (WiFi.status() == WL_CONNECTED) {
    _portalRunning = false;
    Serial.println("WLAN verbunden (nach Portal) – starte NTP-Sync");
    wifiSyncNTP();
    _syncDone = true;
  }
}