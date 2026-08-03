// src/lib/Marquee.h
// Laufschrift für 4-stelliges TM1637 7-Segment-Display
// Verschiebt ein 4-Zeichen-Fenster über einen beliebig langen Text

#pragma once
#include <Arduino.h>
#include <TM1637Display.h>
#include "../../displayHelper.h"

class Marquee {
public:
  // disp       = TM1637Display-Referenz
  // speedMs    = Millisekunden pro Schritt (Default: 350ms)
  // pauseMs    = Pause am Ende bevor neu gestartet wird (Default: 800ms)
  Marquee(TM1637Display& disp,
          unsigned long speedMs = 350,
          unsigned long pauseMs = 800)
    : _disp(disp), _speedMs(speedMs), _pauseMs(pauseMs) {}

  // Text setzen und Laufschrift starten
  // text     = der anzuzeigende Text (beliebige Länge)
  // loops    = wie oft wiederholen (0 = endlos)
  void start(const char* text, uint8_t loops = 0) {
    _text     = text;
    _loops    = loops;
    _loopCount = 0;
    _pos      = 0;
    _running  = true;
    _pausing  = false;
    _lastStep = millis();
    _render();
  }

  void stop() {
    _running = false;
  }

  bool isRunning() const { return _running; }

  // In loop() aufrufen
  void update() {
    if (!_running) return;

    unsigned long now     = millis();
    unsigned long elapsed = now - _lastStep;

    if (_pausing) {
      // Pause am Ende des Textes
      if (elapsed >= _pauseMs) {
        _pausing = false;
        _pos     = 0;

        // Loop-Zähler prüfen
        if (_loops > 0) {
          _loopCount++;
          if (_loopCount >= _loops) {
            _running = false;
            return;
          }
        }
        _lastStep = now;
        _render();
      }
      return;
    }

    if (elapsed >= _speedMs) {
      _lastStep = now;
      _pos++;

      uint8_t textLen = strlen(_text.c_str());

      if (_pos + 4 > textLen) {
        // Ende erreicht → Pause einleiten
        _pausing = true;
      } else {
        _render();
      }
    }
  }

private:
  TM1637Display& _disp;
  unsigned long  _speedMs;
  unsigned long  _pauseMs;

  String        _text;
  uint8_t       _pos       = 0;         // Limit von max. 252 Zeichen! uint16_t wenn mehr Zeichen notwendig werden!
  uint8_t       _loops     = 0;
  uint8_t       _loopCount = 0;
  bool          _running   = false;
  bool          _pausing   = false;
  unsigned long _lastStep  = 0;

  void _render() {
    const char* txt = _text.c_str();
    uint8_t     len = strlen(txt);      // Limit von max. 252 Zeichen! uint16_t wenn mehr Zeichen notwendig werden!
    uint8_t     segs[4];

    for (uint8_t i = 0; i < 4; i++) {
      uint8_t idx = _pos + i;
      segs[i] = (idx < len) ? charToSeg(txt[idx]) : SEG_BLANK;
    }
    _disp.setSegments(segs);
  }
};