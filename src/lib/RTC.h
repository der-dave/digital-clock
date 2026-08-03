// lib/RTC.h
// DS3231 RTC-Klasse – Sekundenerkennung per Polling
// Kein Hardware-Interrupt nötig → keine GPIO-Strapping-Konflikte beim Boot

#pragma once
#include <Wire.h>
#include <DS3231-RTC.h>

class RTC {
public:
  using TickCallback = void (*)();

  RTC(TickCallback onTick = nullptr)
    : _onTick(onTick) {}

  void begin() {
    Wire.begin();                          // SDA=D2/GPIO4, SCL=D1/GPIO5
    _ds.enableOscillator(true, true, 0);   // Oszillator auch bei Batterie aktiv
    _lastSecond = _ds.getSecond();         // Startwert setzen
  }

  // ── In loop() aufrufen – erkennt Sekundenwechsel per Polling ─────────────
  void update() {
    uint8_t sec = _ds.getSecond();
    if (sec != _lastSecond) {
      _lastSecond = sec;
      if (_onTick) _onTick();
    }
  }

  // ── Uhrzeit lesen ────────────────────────────────────────────────────────
  uint8_t getHour() {
    bool h12, pm;
    return _ds.getHour(h12, pm);
  }

  uint8_t getMinute() { return _ds.getMinute(); }
  uint8_t getSecond() { return _ds.getSecond(); }

  // ── Uhrzeit setzen ───────────────────────────────────────────────────────
  void setTime(uint8_t hour, uint8_t minute, uint8_t second = 0) {
    _ds.setSecond(0);        // erst auf 0 setzen um Überlauf zu vermeiden
    _ds.setMinute(minute);
    _ds.setHour(hour);
    _ds.setSecond(second);   // finale Sekunde setzen
    _lastSecond = second;    // Polling-Referenz synchronisieren
  }

  // ── Temperatur ───────────────────────────────────────────────────────────
  // DS3231 interne Messung, ±3°C Genauigkeit laut Datenblatt
  float getTemperature() { return _ds.getTemperature(); }

  bool oscillatorOk() { return _ds.oscillatorCheck(); }

private:
  TickCallback _onTick;
  DS3231       _ds;
  uint8_t      _lastSecond = 255;   // 255 = noch kein Wert gelesen
};
