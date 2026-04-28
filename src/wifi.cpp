// wifi.cpp
#include <ESP8266WiFi.h>
#include <time.h>
#include "wifi.h"
#include "globals.h"

#define NTP_SERVER   "pool.ntp.org"
#define NTP_TIMEZONE "CET-1CEST,M3.5.0,M10.5.0/3"
#define WIFI_TIMEOUT_S 60

// ── Portal-Callback ───────────────────────────────────────────────────────────
void onPortalStart(WiFiManager*) {
  Serial.println("WiFiManager Portal gestartet");
  showLabel(display, "CFG ");
}

// ── Setup: einmalig beim Start, blockierend ───────────────────────────────────
void wifiSetup() {
  WiFi.persistent(false);  // kein EEPROM-Konflikt
  WiFi.mode(WIFI_STA);

  wm.setConfigPortalTimeout(WIFI_TIMEOUT_S);
  wm.setConfigPortalBlocking(true);  // blockierend – Display-Problem vermeiden
  wm.setAPCallback(onPortalStart);

  showLabel(display, "conn");
  bool connected = wm.autoConnect("WILHELM 1");

  if (connected) {
    Serial.println("WLAN verbunden – starte NTP-Sync");
    wifiSyncNTP();
  } else {
    Serial.println("Kein WLAN – starte offline");
    showLabel(display, "oFFL");
    delay(2000);
  }

  // WLAN nach Sync dauerhaft abschalten
  WiFi.disconnect(false);
  WiFi.mode(WIFI_OFF);
  Serial.println("WLAN abgeschaltet");
}

// ── NTP-Sync ──────────────────────────────────────────────────────────────────
void wifiSyncNTP() {
  showLabel(display, "SYnC");
  Serial.println("NTP-Sync...");

  configTzTime(NTP_TIMEZONE, NTP_SERVER);

  // Warten bis echter NTP-Timestamp (kein 1970-Dummy)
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

// ── Loop: nichts mehr zu tun ──────────────────────────────────────────────────
void wifiLoop() {
  // kein automatischer Reconnect gewünscht
}