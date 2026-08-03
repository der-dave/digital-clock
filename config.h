// config.h
// Zentrale Konfiguration – alle Konstanten an einem Ort

#pragma once

// ── Gerät ─────────────────────────────────────────────────────────────────────
#define DEVICE_NAME           "WILHELM 1"
#define BOOT_SPLASH_LOOPS     1      // wie oft der Name im Boot durchläuft (0 = Splash aus)

// ── Firmware ──────────────────────────────────────────────────────────────────
#define FIRMWARE_VERSION      "1.1.0"

// ── Pins ──────────────────────────────────────────────────────────────────────
#define PIN_TM_CLK            14    // D5  TM1637 CLK
#define PIN_TM_DIO             0    // D3  TM1637 DIO  (kein Strapping-Pin!)
#define PIN_BTN_MENU          12    // D6  Button Menü  (linker Button)
#define PIN_BTN_ENTER         13    // D7  Button Enter (rechter Button)
// DS3231: SDA = D2 (GPIO4), SCL = D1 (GPIO5) → von Wire.begin() verwaltet
// DS3231: INT/SQW wird nicht verwendet (Polling statt Interrupt)

// ── Display ───────────────────────────────────────────────────────────────────
#define DEFAULT_BRIGHTNESS     5    // 0–7
#define MENU_TIMEOUT_MS     2000    // Rücksprung zur Uhr nach Inaktivität (ms)

// ── Button ────────────────────────────────────────────────────────────────────
#define BTN_DEBOUNCE_MS       50    // Entprellzeit (ms)
#define BTN_LONGPRESS_MS    1000    // Long-Press Schwelle (ms)

// ── WiFi ──────────────────────────────────────────────────────────────────────
#define WIFI_AP_NAME      DEVICE_NAME   // Name des Konfigurations-Access-Points
#define WIFI_TIMEOUT_S       120        // Portal-Timeout in Sekunden

// ── NTP ───────────────────────────────────────────────────────────────────────
#define NTP_SERVER       "pool.ntp.org"
#define NTP_TIMEZONE     "CET-1CEST,M3.5.0,M10.5.0/3"   // Deutschland mit DST
#define NTP_MIN_TIMESTAMP 1700000000UL  // Nov 2023 – alles darunter = ungültig

// ── OTA ───────────────────────────────────────────────────────────────────────
#define OTA_WAIT_MS          30000      // Wartezeit für Update-Bestätigung (ms)
#define OTA_GITHUB_USER     "der-dave"
#define OTA_GITHUB_REPO     "digital-clock"

// Testmodus: 1 = lokaler Python-Server, 0 = GitHub Releases
#define OTA_TEST_MODE           0
#define OTA_TEST_HOST       "192.168.1.2:8000"

#if OTA_TEST_MODE
  #define OTA_VERSION_URL   "http://" OTA_TEST_HOST "/version.txt"
  #define OTA_FIRMWARE_URL  "http://" OTA_TEST_HOST "/firmware.bin"
#else
  #define OTA_VERSION_URL   "https://github.com/" OTA_GITHUB_USER "/" OTA_GITHUB_REPO \
                            "/releases/latest/download/version.txt"
  #define OTA_FIRMWARE_URL  "https://github.com/" OTA_GITHUB_USER "/" OTA_GITHUB_REPO \
                            "/releases/latest/download/firmware.bin"
#endif

// ── OTA-Displaytexte ──────────────────────────────────────────────────────────
#define TXT_OTA_CHECKING  "UPDATE"
#define TXT_OTA_CURRENT   "OK"
#define TXT_OTA_FOUND     "UPDATE FOUND - PRESS ENTER"
#define TXT_OTA_LOADING   "LOADING"
#define TXT_OTA_FAILED    "UPDATE FAILED"
#define TXT_OTA_SKIPPED   "NOT UPDATED"
#define TXT_OTA_NOWIFI    "NO INTERNET"
#define TXT_OTA_INTERNAL  "INTERNAL ERROR"