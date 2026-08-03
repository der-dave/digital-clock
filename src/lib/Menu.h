// lib/Menu.h
// Generische Menü-Klasse – Zustandsautomat für CLOCK / MENU / SUBMENU
// Display-agnostisch: Rendering über Callbacks

#pragma once
#include <Arduino.h>
#include <TM1637Display.h>

// ── Einzelner Menüeintrag ─────────────────────────────────────────────────────
struct MenuItem {
  const char* label;              // Anzeigename (max. 4 Zeichen für 7-Segment)
  void (*onEnter)() = nullptr;    // Aufgerufen beim Bestätigen mit Enter
  void (*onExit)()  = nullptr;    // Aufgerufen beim Verlassen (optional)
};

// ── Zustandsautomat ───────────────────────────────────────────────────────────
enum class MenuState {
  CLOCK,    // Normalbetrieb → Uhr wird angezeigt
  MENU,     // Hauptmenü geöffnet
  SUBMENU   // Untermenü aktiv
};

// ── Menü-Klasse ───────────────────────────────────────────────────────────────
class Menu {
public:
  using RenderFunc = void (*)(const char* label);

  Menu(MenuItem*   items,
       uint8_t     count,
       TM1637Display* disp,
       RenderFunc  menuRenderCb,
       unsigned long timeoutMs = 5000)
    : _items(items), _count(count),
      _disp(disp),
      _menuRenderCb(menuRenderCb),
      _timeoutMs(timeoutMs) {}

  // ── In loop() aufrufen ────────────────────────────────────────────────────
  void update() {
    // Timeout: bei Inaktivität zur Uhr zurück
    if (_state != MenuState::CLOCK) {
      if (millis() - _lastActivity > _timeoutMs) {
        returnToClock();
      }
    }
    if (_needsRedraw) {
      _render();
      _needsRedraw = false;
    }
  }

  // ── Button Enter: Bestätigen / Menü öffnen ────────────────────────────────
  void onConfirm() {
    _lastActivity = millis();
    switch (_state) {
      case MenuState::CLOCK:
        _state       = MenuState::MENU;
        _currentIdx  = 0;
        _needsRedraw = true;
        break;
      case MenuState::MENU:
        _state = MenuState::SUBMENU;
        if (_items[_currentIdx].onEnter) _items[_currentIdx].onEnter();
        _needsRedraw = true;
        break;
      case MenuState::SUBMENU:
        // Untermenü-Handler ist selbst verantwortlich
        break;
    }
  }

  // ── Button Menü: weiterschalten ───────────────────────────────────────────
  void onNext() {
    _lastActivity = millis();
    if (_state == MenuState::MENU) {
      _currentIdx  = (_currentIdx + 1) % _count;
      _needsRedraw = true;
    }
  }

  // ── Zur Uhr zurückspringen ────────────────────────────────────────────────
  void returnToClock() {
    if (_state == MenuState::SUBMENU && _items[_currentIdx].onExit) {
      _items[_currentIdx].onExit();
    }
    _state       = MenuState::CLOCK;
    _needsRedraw = true;
  }

  // ── Inaktivitäts-Timer zurücksetzen ──────────────────────────────────────
  void resetTimeout() { _lastActivity = millis(); }

  // ── Zustand abfragen ──────────────────────────────────────────────────────
  MenuState getState()      const { return _state; }
  uint8_t   getCurrentIdx() const { return _currentIdx; }

private:
  MenuItem*      _items;
  uint8_t        _count;
  TM1637Display* _disp;
  RenderFunc     _menuRenderCb = nullptr;
  unsigned long  _timeoutMs;

  MenuState      _state        = MenuState::CLOCK;
  uint8_t        _currentIdx   = 0;
  unsigned long  _lastActivity = 0;
  bool           _needsRedraw  = true;

  void _render() {
    switch (_state) {
      case MenuState::CLOCK:
        // Uhr-Rendering läuft über clockLoop() → hier nichts tun
        break;
      case MenuState::MENU:
        if (_menuRenderCb) _menuRenderCb(_items[_currentIdx].label);
        break;
      case MenuState::SUBMENU:
        // Untermenü rendert selbst via onEnter()
        break;
    }
  }
};
