// hal/display.cpp
// Hardware Abstraction Layer – TM1637 Display

#include <Arduino.h>
#include "../../globals.h"
#include "../../displayHelper.h"
#include "../services/settings.h"
#include "display.h"
#include "../../config.h"

// ── Laufzeit-Helligkeit ───────────────────────────────────────────────────────
static uint8_t currentBrightness = DEFAULT_BRIGHTNESS;

// ── Setup ─────────────────────────────────────────────────────────────────────
void displaySetup() {
  currentBrightness = loadBrightness();
  display.setBrightness(currentBrightness);
  // Initiale Uhrzeit anzeigen – Werte aus RTC lesen
  showTime(display, rtc.getHour(), rtc.getMinute(), true);
  Serial.printf("displaySetup() – Helligkeit: %d\n", currentBrightness);
}

// ── Loop ──────────────────────────────────────────────────────────────────────
void displayLoop() {
  static MenuState lastState = MenuState::CLOCK;

  // Solange die Laufschrift läuft, gilt das Menü als "aktiv"
  if (menu.getState() == MenuState::MENU && marquee.isRunning()) {
    menu.resetTimeout();
  }

  menu.update();

  // Zustandswechsel Menu-Klassse erkennen
  MenuState st = menu.getState();
  if (st != lastState) {
    lastState = st;
    if (st != MenuState::MENU) marquee.stop();   // Laufschrift nur im Hauptmenü
    if (st == MenuState::CLOCK)                  // sofort wieder Uhrzeit zeigen
      showTime(display, rtc.getHour(), rtc.getMinute(), true);
  }

  marquee.update();
}

// ── Helligkeit ────────────────────────────────────────────────────────────────
void enterBrightness() {
  currentBrightness = loadBrightness();
  showBrightness();
}

void showBrightness() {
  display.setBrightness(currentBrightness);

  uint8_t segs[4];
  segs[0] = charToSeg('b');
  segs[1] = charToSeg('r');
  segs[2] = SEG_BLANK;
  segs[3] = charToSeg('0' + currentBrightness);

  display.setSegments(segs);   // 1. Übertragung: Helligkeit übernehmen
  display.setSegments(segs);   // 2. Übertragung: mit neuer Helligkeit darstellen
}

void brightnessUp() {
  currentBrightness = (currentBrightness < 7) ? currentBrightness + 1 : 0;
  showBrightness();
  saveBrightness(currentBrightness);
}

// ── Temperatur ────────────────────────────────────────────────────────────────
void showTemperature() {
  float   temp     = rtc.getTemperature();
  int     tempInt  = (int)temp;
  int     tempFrac = abs((int)(temp * 10)) % 10;
  int     dispVal  = abs(tempInt) * 10 + tempFrac;

  // Vorzeichen: negative Temperaturen mit führendem Minus
  uint8_t segs[4];
  if (temp < 0) {
    segs[0] = SEG_MINUS;
    segs[1] = charToSeg('0' + abs(tempInt) / 10);
    segs[2] = charToSeg('0' + abs(tempInt) % 10);
    segs[3] = SEG_DEGREE;
    display.setSegments(segs);
  } else {
    // showNumberDecEx: Dezimalpunkt nach Stelle 2 (0b00100000)
    display.showNumberDecEx(dispVal, 0b00100000, false, 4, 0);
    // → zeigt z.B. "23.7"
  }
}

// ── showMessage ───────────────────────────────────────────────────────────────
// Bei kurzen Texten: statisch anzeigen. Bei langen: einmal durchscrollen.
// Blockiert bewusst – für Statusmeldungen außerhalb des Normalbetriebs.
void showMessage(const char* text, uint8_t loops) {
  if (strlen(text) <= 4) {
    marquee.stop();
    showLabel(display, text);
    delay(1200);
    return;
  }

  char buf[96];
  snprintf(buf, sizeof(buf), "    %s    ", text);
  marquee.start(buf, loops);

  while (marquee.isRunning()) {
    marquee.update();
    yield();               // WDT füttern – Pflicht auf dem ESP8266
  }
  marquee.stop();
}

// ── showMessageAbortable ──────────────────────────────────────────────────────
bool showMessageAbortable(const char* text, uint8_t loops) {
  pinMode(PIN_BTN_ENTER, INPUT_PULLUP);

  if (strlen(text) <= 4) {
    marquee.stop();
    showLabel(display, text);
  } else {
    char buf[96];
    snprintf(buf, sizeof(buf), "    %s    ", text);
    marquee.start(buf, loops);
  }

  unsigned long start = millis();
  while (marquee.isRunning() || (millis() - start < 1200)) {
    if (digitalRead(PIN_BTN_ENTER) == LOW) {
      while (digitalRead(PIN_BTN_ENTER) == LOW) yield();   // Loslassen abwarten
      marquee.stop();
      return true;
    }
    marquee.update();
    yield();
  }
  marquee.stop();
  return false;
}