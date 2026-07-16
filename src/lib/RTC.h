// RTC.h

#pragma once
#include <Wire.h>
#include <DS3231-RTC.h>

class RTC {
public:
  using TickCallback = void (*)();

  // intPin      = GPIO-Nummer des INT/SQW-Pins
  // onTick      = wird jede Sekunde aufgerufen (außerhalb der ISR, via update())
  RTC(TickCallback onTick = nullptr)
    : _onTick(onTick) {}

  void begin() {
    Wire.begin();

    // 1 Hz Rechteck auf INT/SQW: outputSQW=true, battery=true, freq=0 (1Hz)
    _ds.enableOscillator(true, true, 0);
  }

  // In loop() aufrufen – führt onTick-Callback außerhalb der ISR aus
  void update() {
    uint8_t sec = _ds.getSecond();
    if (sec != _lastSecond) {      // neue Sekunde erkannt
      _lastSecond = sec;
      if (_onTick) _onTick();
    }
  }

  // ── Uhrzeit lesen ──────────────────────────────────────────────────────────
  uint8_t getHour() {
    bool h12, pm;
    return _ds.getHour(h12, pm);
  }

  uint8_t getMinute() { return _ds.getMinute(); }
  uint8_t getSecond() { return _ds.getSecond(); }

  // ── Uhrzeit setzen ─────────────────────────────────────────────────────────
  void setTime(uint8_t hour, uint8_t minute, uint8_t second = 0) {
    _ds.setHour(hour);
    _ds.setMinute(minute);
    _ds.setSecond(second);  // setzt auch den OSF-Flag zurück → startet Oszillator
    _lastSecond = second;
  }

  // ── Temperatur ─────────────────────────────────────────────────────────────
  // Laut Datenblatt +-3°C Genauigkeit
  float getTemperature() { return _ds.getTemperature(); }

  // ── Hilfsmethoden ──────────────────────────────────────────────────────────
  bool oscillatorOk() { return _ds.oscillatorCheck(); }

private:
  //uint8_t      _intPin;
  TickCallback _onTick;
  DS3231       _ds;
  uint8_t      _lastSecond = 255;  // 255 = noch kein Wert gelesen
};