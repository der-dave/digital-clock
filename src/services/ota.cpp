// services/ota.cpp
// OTA-Update Service – GitHub Releases oder lokaler Testserver
// Ablauf: Version prüfen → Countdown → Enter = Update, Timeout = Skip

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClientSecure.h>
#include <memory>
#include "../../globals.h"
#include "../../config.h"
#include "../hal/display.h"    // showMessage, showMessageAbortable
#include "ota.h"

void otaSetup() {
  Serial.printf("otaSetup() – Firmware v%s\n", FIRMWARE_VERSION);
  Serial.printf("otaSetup() – Quelle: %s\n", OTA_VERSION_URL);
}

// ── Passenden Client bauen: TLS nur bei https:// ─────────────────────────────
static std::unique_ptr<WiFiClient> makeClient(const char* url) {
  if (strncmp(url, "https:", 6) == 0) {
    auto* c = new WiFiClientSecure();
    c->setInsecure();          // ohne Zertifikatsprüfung – für die Uhr okay
    return std::unique_ptr<WiFiClient>(c);
  }
  return std::unique_ptr<WiFiClient>(new WiFiClient());
}

// ── "1.2.3" zerlegen – false wenn das Format nicht stimmt ───────────────────
static bool parseVersion(const String& s, int& maj, int& min, int& pat) {
  maj = min = pat = 0;
  return sscanf(s.c_str(), "%d.%d.%d", &maj, &min, &pat) == 3;
}

static bool isNewerVersion(const String& current, const String& latest) {
  int cMaj, cMin, cPat, lMaj, lMin, lPat;
  if (!parseVersion(current, cMaj, cMin, cPat)) return false;
  if (!parseVersion(latest,  lMaj, lMin, lPat)) {
    Serial.printf("otaCheck() – unlesbare Version: \"%s\"\n", latest.c_str());
    return false;
  }
  if (lMaj != cMaj) return lMaj > cMaj;
  if (lMin != cMin) return lMin > cMin;
  return lPat > cPat;
}

// ── Download + Flash ─────────────────────────────────────────────────────────
static void doUpdate() {
  showMessage(TXT_OTA_LOADING);
  Serial.printf("doUpdate() – lade %s\n", OTA_FIRMWARE_URL);
  Serial.printf("doUpdate() – freier Heap: %u Byte\n", ESP.getFreeHeap());

  auto client = makeClient(OTA_FIRMWARE_URL);

  // Fortschritt in Prozent – der Download dauert je nach WLAN 10–30 s
  ESPhttpUpdate.onProgress([](int cur, int total) {
    static int lastPct = -1;
    int pct = total ? (int)((cur * 100L) / total) : 0;
    if (pct != lastPct) {
      lastPct = pct;
      display.showNumberDec(pct, false);    // rechtsbündig: "  7", " 42", "100"
    }
  });

  ESPhttpUpdate.setLedPin(LED_BUILTIN, LOW);
  ESPhttpUpdate.rebootOnUpdate(true);
  ESPhttpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  t_httpUpdate_return result = ESPhttpUpdate.update(*client, OTA_FIRMWARE_URL);

  switch (result) {
    case HTTP_UPDATE_FAILED:
      Serial.printf("doUpdate() – Fehler (%d): %s\n",
                    ESPhttpUpdate.getLastError(),
                    ESPhttpUpdate.getLastErrorString().c_str());
      showMessage(TXT_OTA_FAILED);
      break;
    case HTTP_UPDATE_NO_UPDATES:
      Serial.println("doUpdate() – Server meldet: kein Update");
      showMessage(TXT_OTA_INTERNAL);
      break;
    case HTTP_UPDATE_OK:
      break;   // wird nie erreicht – rebootOnUpdate(true)
  }
}

// ── Countdown mit Bestätigung ────────────────────────────────────────────────
static bool waitForConfirm() {
  // 1. Laufschrift – Enter währenddessen zählt bereits
  if (showMessageAbortable(TXT_OTA_FOUND, 1)) return true;

  // 2. Numerischer Countdown – Timer läuft erst jetzt
  unsigned long start = millis();
  while (millis() - start < OTA_WAIT_MS) {
    uint8_t secsLeft = (OTA_WAIT_MS - (millis() - start) + 999) / 1000;

    uint8_t segs[4];
    segs[0] = charToSeg('E');            // E = Enter
    segs[1] = SEG_BLANK;
    segs[2] = secsLeft >= 10 ? charToSeg('0' + secsLeft / 10) : SEG_BLANK;
    segs[3] = charToSeg('0' + secsLeft % 10);
    display.setSegments(segs);

    if (digitalRead(PIN_BTN_ENTER) == LOW) {
      Serial.println("otaCheck() – bestätigt");
      while (digitalRead(PIN_BTN_ENTER) == LOW) yield();
      return true;
    }
    delay(50);
  }
  return false;
}

// ── Haupt-Funktion ───────────────────────────────────────────────────────────
void otaCheck() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("otaCheck() – kein WLAN, übersprungen");
    showMessage(TXT_OTA_NOWIFI);
    return;
  }

  showMessage(TXT_OTA_CHECKING);
  Serial.println("otaCheck() – prüfe Version...");

  auto client = makeClient(OTA_VERSION_URL);
  HTTPClient http;
  http.setTimeout(8000);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  if (!http.begin(*client, OTA_VERSION_URL)) {
    Serial.println("otaCheck() – http.begin() fehlgeschlagen");
    showMessage(TXT_OTA_INTERNAL);
    return;
  }

  int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    Serial.printf("otaCheck() – Version-Check fehlgeschlagen (HTTP %d)\n", httpCode);
    http.end();
    showMessage(TXT_OTA_FAILED);
    delay(1500);
    return;
  }

  String latest = http.getString();
  latest.trim();
  http.end();

  Serial.printf("otaCheck() – aktuell: v%s, online: v%s\n",
                FIRMWARE_VERSION, latest.c_str());

  if (!isNewerVersion(FIRMWARE_VERSION, latest)) {
    Serial.println("otaCheck() – Firmware aktuell");
    showMessage(TXT_OTA_CURRENT);
    delay(1500);
    return;
  }

  Serial.printf("otaCheck() – Update v%s verfügbar\n", latest.c_str());

  if (waitForConfirm()) {
    doUpdate();
  } else {
    Serial.println("otaCheck() – Timeout, kein Update");
    showMessage(TXT_OTA_SKIPPED);
    delay(1500);
  }

  btnEnter.clearPending();   // siehe unten
}