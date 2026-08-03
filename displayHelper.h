// displayHelper.h
// Hilfsfunktionen für avishorp/TM1637 – 4-stellige 7-Segment-Anzeige
// Segment-Bits: Xgfedcba

#pragma once
#include <TM1637Display.h>

// ── Segment-Tabellen ─────────────────────────────────────────────────────────

static const uint8_t CHAR_MAP[] PROGMEM = {
  //A           B           C           D           E
  0b01110111, 0b01111100, 0b00111001, 0b01011110, 0b01111001,
  //F           G           H           I           J
  0b01110001, 0b00111101, 0b01110100, 0b00110000, 0b00011110,
  //K           L           M           N           O
  0b01110000, 0b00111000, 0b00010101, 0b01010100, 0b00111111,
  //P           Q           R           S           T
  0b01110011, 0b01101111, 0b01010000, 0b01101101, 0b01111000,
  //U           V           W           X           Y
  0b00111110, 0b00011100, 0b00101010, 0b01110110, 0b01101110, 
  // Z
  0b01011011
};

static const uint8_t DIGIT_MAP[10] PROGMEM = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

static const uint8_t SEG_MINUS  = 0b01000000;  // -
static const uint8_t SEG_BLANK  = 0b00000000;  // (leer)
static const uint8_t SEG_DEGREE = 0b01100011;  // °

// ── Zeichen → Segment-Byte ────────────────────────────────────────────────────
inline uint8_t charToSeg(char c) {
  if (c >= 'A' && c <= 'Z') return pgm_read_byte(&CHAR_MAP[c - 'A']);
  if (c >= 'a' && c <= 'z') return pgm_read_byte(&CHAR_MAP[c - 'a']);
  if (c >= '0' && c <= '9') return pgm_read_byte(&DIGIT_MAP[c - '0']);
  if (c == '-')              return SEG_MINUS;
  if (c == ' ')              return SEG_BLANK;
  if ((uint8_t)c == 0xB0)   return SEG_DEGREE;  // ° = Latin-1 0xB0
  return SEG_BLANK;
}

// ── Text anzeigen (max. 4 Zeichen, rechtsbündig) ─────────────────────────────
inline void showLabel(TM1637Display& disp, const char* text) {
  uint8_t segs[4] = { SEG_BLANK, SEG_BLANK, SEG_BLANK, SEG_BLANK };
  uint8_t len     = strnlen(text, 4);
  uint8_t offset  = 4 - len;
  for (uint8_t i = 0; i < len; i++) {
    segs[offset + i] = charToSeg(text[i]);
  }
  disp.setSegments(segs);
}

// ── Uhrzeit anzeigen: HH:MM mit optionalem Doppelpunkt ───────────────────────
inline void showTime(TM1637Display& disp,
                     uint8_t hours, uint8_t minutes,
                     bool colon = true) {
  // Bereichsprüfung verhindert 2665-Bug bei ungültigen Werten
  hours   = hours   % 24;
  minutes = minutes % 60;
  int timeVal = (int)hours * 100 + (int)minutes;
  disp.showNumberDecEx(timeVal, colon ? 0b01000000 : 0, true, 4, 0);
}
