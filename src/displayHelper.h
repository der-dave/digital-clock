// DisplayHelper.h

// Hilfsfunktionen für avishorp/TM1637 – 4-stellige 7-Segment-Anzeige

#pragma once
#include <TM1637Display.h>

// Segment-Encoding für darstellbare Buchstaben (A–Z soweit möglich)
// Bits: Xgfedcba
static const uint8_t CHAR_MAP[] PROGMEM = {
  //A           B           C           D           E
  0b01110111, 0b01111100, 0b00111001, 0b01011110, 0b01111001,
  //F           G           H           I           J
  0b01110001, 0b00111101, 0b01110110, 0b00110000, 0b00011110,
  //K           L           M           N           O
  0b01110110, 0b00111000, 0b00000000, 0b01010100, 0b00111111,
  //P           Q           R           S           T
  0b01110011, 0b01101111, 0b01010000, 0b01101101, 0b01111000,
  //U           V           W           X           Y
  0b00111110, 0b00111110, 0b00000000, 0b01110110, 0b01101110,
  //Z
  0b01011011
};

// Segment-Encoding für darstellbare Zahel (0-9)
// Bits: Xgfedcba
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

static const uint8_t SEG_MINUS  = 0b01000000; // -
static const uint8_t SEG_BLANK  = 0b00000000; // (leer)
static const uint8_t SEG_DEGREE = 0b01100011; // °

// Wandelt ein Zeichen in sein Segment-Byte um
inline uint8_t charToSeg(char c) {
  if (c >= 'A' && c <= 'Z') return pgm_read_byte(&CHAR_MAP[c - 'A']);
  if (c >= 'a' && c <= 'z') return pgm_read_byte(&CHAR_MAP[c - 'a']);
  if (c >= '0' && c <= '9') return pgm_read_byte(&DIGIT_MAP[c - '0']);
  if (c == '-') return SEG_MINUS;
  if (c == ' ') return SEG_BLANK;
  if ((uint8_t)c == 0xB0)   return SEG_DEGREE; // ° = 0xB0 in Latin-1
  return SEG_BLANK;
}

// Zeigt einen max. 4-Zeichen langen String auf dem Display
// Kürzere Strings werden rechtsbündig aufgefüllt
inline void showLabel(TM1637Display& disp, const char* text) {
  uint8_t segs[4] = { SEG_BLANK, SEG_BLANK, SEG_BLANK, SEG_BLANK };
  uint8_t len = strnlen(text, 4);
  uint8_t offset = 4 - len; // rechtsbündig
  for (uint8_t i = 0; i < len; i++) {
    segs[offset + i] = charToSeg(text[i]);
  }
  disp.setSegments(segs);
}

// Zeigt die Uhrzeit an: HH:MM mit blinkendem Doppelpunkt
// colon = true → Doppelpunkt an
inline void showTime(TM1637Display& disp, uint8_t hours, uint8_t minutes, bool colon = true) {
  // showNumberDecEx: Zahl, dots-Bitmask, leading_zero, length, pos
  // 0b01000000 = Bit 6 gesetzt → Doppelpunkt zwischen Stelle 1 und 2
  int timeVal = hours * 100 + minutes;
  disp.showNumberDecEx(timeVal, colon ? 0b01000000 : 0, true, 4, 0);
}