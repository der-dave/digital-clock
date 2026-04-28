// Menu.h

#pragma once
#include <Arduino.h>

// ── Einzelner Menüeintrag ─────────────────────────────────────────────────────
struct MenuItem {
  const char* label;         // Anzeigename  z.B. "brIt" / "tIME"
  void (*onEnter)() = nullptr; // Wird beim Bestätigen (Btn1) aufgerufen
  void (*onExit)()  = nullptr; // Wird beim Verlassen aufgerufen (optional)
};

// ── Zustandsautomat ───────────────────────────────────────────────────────────
enum class MenuState {
  CLOCK,    // Normalbetrieb → Uhr wird angezeigt
  MENU,     // Hauptmenü ist offen
  SUBMENU   // Ein Untermenü ist aktiv
};

// ── Menü-Klasse ───────────────────────────────────────────────────────────────
class Menu {
public:
  using ClockRenderFunc = void (*)();
  using RenderFunc = void (*)(const char* label);

  // items        = Array von MenuItems
  // count        = Anzahl der Einträge
  // disp         = Funktion, die einen String ans Display schickt
  // timeoutMs    = Inaktivität bis Rücksprung zur Uhr (default 5s)
  Menu(MenuItem* items, uint8_t count,
     TM1637Display* disp,
     ClockRenderFunc clockRenderCb,
     RenderFunc menuRenderCb,
     unsigned long timeoutMs = 5000)
  : _items(items), _count(count),
    _disp(disp), 
    _clockRenderCb(clockRenderCb),
    _menuRenderCb(menuRenderCb),
    _timeoutMs(timeoutMs) {}

  // ── Öffentliche API ─────────────────────────────────────────────────────────

  // In loop() aufrufen – prüft Timeout
  void update() {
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

  // Button 1 – Bestätigen / Menü öffnen
  void onConfirm() {
    _lastActivity = millis();

    switch (_state) {
      case MenuState::CLOCK:
        // → Menü öffnen
        _state       = MenuState::MENU;
        _currentIdx  = 0;
        _needsRedraw = true;
        break;

      case MenuState::MENU:
        // → Untermenü betreten
        _state = MenuState::SUBMENU;
        if (_items[_currentIdx].onEnter) {
          _items[_currentIdx].onEnter();
        }
        _needsRedraw = true;
        break;

      case MenuState::SUBMENU:
        // Bestätigen innerhalb des Untermenüs – liegt in der Verantwortung
        // des jeweiligen onEnter-Handlers; hier nur Aktivität registrieren
        break;
    }
  }

  // Button 2 – Weiterschalten / Zurück
  void onNext() {
    _lastActivity = millis();

    switch (_state) {
      case MenuState::CLOCK:
        // Im Uhrmodus keine Funktion (oder später z.B. Datum zeigen)
        break;

      case MenuState::MENU:
        _currentIdx  = (_currentIdx + 1) % _count;
        _needsRedraw = true;
        break;

      case MenuState::SUBMENU:
        // Weiterschalten liegt im Untermenü-Handler
        break;
    }
  }

  // Erlaubt Untermenüs, selbst zur Uhr zurückzuspringen
  void returnToClock() {
    if (_state == MenuState::SUBMENU && _items[_currentIdx].onExit) {
      _items[_currentIdx].onExit();
    }
    _state       = MenuState::CLOCK;
    _needsRedraw = true;
  }

  // Timeout Menürücksprung zurücksetzen, wenn Aktivität im Menü stattfindet
  void resetTimeout() {
    _lastActivity = millis();
  }

  // Untermenüs können onConfirm/onNext an das Menü zurückdelegieren
  MenuState getState()      const { return _state; }
  uint8_t   getCurrentIdx() const { return _currentIdx; }

private:
  
  MenuItem*       _items;
  uint8_t         _count;
  //DisplayFunc     _display;
  TM1637Display*  _disp;
  ClockRenderFunc _clockRenderCb;
  RenderFunc      _menuRenderCb = nullptr;
  unsigned long   _timeoutMs;

  MenuState       _state        = MenuState::CLOCK;
  uint8_t         _currentIdx   = 0;
  unsigned long   _lastActivity = 0;
  bool            _needsRedraw  = true;

  void _render() {
  switch (_state) {
    case MenuState::CLOCK:
      // Uhrzeit-Rendering liegt beim Aufrufer (loop), hier nur Trigger
      if (_clockRenderCb) _clockRenderCb();
      break;
    case MenuState::MENU:
      if (_menuRenderCb) _menuRenderCb(_items[_currentIdx].label);
      break;
    case MenuState::SUBMENU:
      // Untermenü rendert selbst
      break;
    }
  }
};