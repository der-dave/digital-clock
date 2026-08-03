// lib/Button.h
// Interrupt-basierte Button-Klasse für ESP8266
// Unterstützt: kurzer Druck, Loslassen, langer Druck

#pragma once
#include <Arduino.h>

class Button {
public:
  using Callback = void (*)();

  Button(uint8_t pin,
         unsigned long debounceMs  = 50,
         unsigned long longPressMs = 2000)
    : _pin(pin), _debounceMs(debounceMs), _longPressMs(longPressMs) {}

  void begin(Callback onPress     = nullptr,
             Callback onRelease   = nullptr,
             Callback onLongPress = nullptr) {
    _onPress     = onPress;
    _onRelease   = onRelease;
    _onLongPress = onLongPress;
    pinMode(_pin, INPUT_PULLUP);
    attachInterruptArg(digitalPinToInterrupt(_pin), _isr, this, CHANGE);
  }

  void update() {
    unsigned long now = millis();

    // ── Press verarbeiten ────────────────────────────────────────────────────
    if (_pressedPending) {
      _pressedPending = false;
      _longPressFired = false;
      _pressStart     = now;
      if (_onPress) _onPress();
    }

    // ── Long-Press prüfen (vor Release, damit nicht geblockt wird) ───────────
    if (_isPressed && !_longPressFired) {
      if (now - _pressStart >= _longPressMs) {
        _longPressFired = true;
        if (_onLongPress) _onLongPress();
      }
    }

    // ── Release verarbeiten ──────────────────────────────────────────────────
    if (_releasedPending) {
      _releasedPending = false;
      if (_onRelease) _onRelease();
    }
  }

  // Gepufferte Events verwerfen (z.B. nach blockierenden Phasen wie OTA)
  void clearPending() {
    noInterrupts();
    _pressedPending  = false;
    _releasedPending = false;
    _longPressFired  = true;   // verhindert Long-Press aus altem Druck
    interrupts();
  }

  bool isPressed() const { return _isPressed; }

private:
  uint8_t       _pin;
  unsigned long _debounceMs;
  unsigned long _longPressMs;

  Callback      _onPress     = nullptr;
  Callback      _onRelease   = nullptr;
  Callback      _onLongPress = nullptr;

  volatile bool _isPressed       = false;
  volatile bool _pressedPending  = false;
  volatile bool _releasedPending = false;
  volatile bool _longPressFired  = false;

  unsigned long _pressStart    = 0;  // nur in update() → nicht volatile
  unsigned long _lastInterrupt = 0;

  static void IRAM_ATTR _isr(void* arg) {
    Button* self = reinterpret_cast<Button*>(arg);
    unsigned long now = millis();

    if (now - self->_lastInterrupt < self->_debounceMs) return;

    // Zustand selbst tracken statt auf digitalRead() zu vertrauen
    // verhindert CHANGE-Probleme auf ESP8266-Klonen
    if (!self->_isPressed) {
      if (digitalRead(self->_pin) == LOW) {
        self->_lastInterrupt  = now;
        self->_isPressed      = true;
        self->_pressedPending = true;
      }
    } else {
      if (digitalRead(self->_pin) == HIGH) {
        self->_lastInterrupt   = now;
        self->_isPressed       = false;
        self->_releasedPending = true;
      }
    }
  }
};
