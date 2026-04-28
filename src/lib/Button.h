// Button.h

#pragma once
#include <Arduino.h>

class Button {
public:
  using Callback = void (*)();

  Button(uint8_t pin, unsigned long debounceMs = 50, unsigned long longPressMs = 800)
    : _pin(pin), _debounceMs(debounceMs), _longPressMs(longPressMs) {}

  void begin(Callback onPress = nullptr,
             Callback onRelease = nullptr,
             Callback onLongPress = nullptr) {
    _onPress     = onPress;
    _onRelease   = onRelease;
    _onLongPress = onLongPress;
    pinMode(_pin, INPUT_PULLUP);
    attachInterruptArg(
      digitalPinToInterrupt(_pin),
      _isr, this,
      CHANGE
    );
  }

  void update() {
    unsigned long now = millis();

    // ── Press-Event aus ISR verarbeiten ───────────────────────────────────
    if (_pressedPending) {
      _pressedPending = false;
      _pressStart     = now;   // ✅ pressStart sicher im loop()-Kontext setzen
      _longPressFired = false;
      if (_onPress) _onPress();
    }

    // ── Release-Event aus ISR verarbeiten ─────────────────────────────────
    if (_releasedPending) {
      _releasedPending = false;
      if (_onRelease) _onRelease();
    }

    // ── Long-Press: sicher im loop()-Kontext prüfen ───────────────────────
    if (_isPressed && !_longPressFired) {
      if (now - _pressStart >= _longPressMs) {
        _longPressFired = true;
        if (_onLongPress) _onLongPress();
      }
    }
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

  // ✅ NICHT volatile – wird nur in update() (loop-Kontext) geschrieben/gelesen
  unsigned long _pressStart    = 0;
  unsigned long _lastInterrupt = 0;

  static void IRAM_ATTR _isr(void* arg) {
    Button* self = reinterpret_cast<Button*>(arg);
    unsigned long now = millis();

    // Debounce
    if (now - self->_lastInterrupt < self->_debounceMs) return;
    self->_lastInterrupt = now;

    bool pinHigh = digitalRead(self->_pin);

    if (!pinHigh && !self->_isPressed) {
      self->_isPressed      = true;
      self->_pressedPending = true;   // pressStart wird in update() gesetzt
    } else if (pinHigh && self->_isPressed) {
      self->_isPressed       = false;
      self->_releasedPending = true;
    }
  }
};