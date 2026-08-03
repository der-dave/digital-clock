// hal/input.cpp
// Hardware Abstraction Layer – Button-Eingabe & Menüsteuerung

#include <Arduino.h>
#include "../../globals.h"
#include "../../config.h"
#include "display.h"
#include "input.h"

void inputSetup() {
  // ── Button Menü (linker Button) ───────────────────────────────────────────
  btnMenu.begin(
    // Kurzer Druck
    []() {
      Serial.println("[btnMenu] kurzer Druck");
      if (menu.getState() == MenuState::SUBMENU &&
          menu.getCurrentIdx() == 0) {    // Index 0 = Helligkeit
        brightnessUp();
        menu.resetTimeout();
      } else {
        menu.onNext();
      }
    },
    // Loslassen (kein Logging – zu viel Output)
    nullptr,
    // Langer Druck (reserviert für spätere Erweiterung)
    nullptr
  );

  // ── Button Enter (rechter Button) ────────────────────────────────────────
  btnEnter.begin(
    // Kurzer Druck → Menü bestätigen / öffnen
    []() {
      Serial.println("[btnEnter] kurzer Druck");
      menu.onConfirm();
    },
    // Loslassen
    nullptr,
    // Langer Druck → immer zur Uhr zurück
    []() {
      Serial.println("[btnEnter] langer Druck → returnToClock");
      menu.returnToClock();
    }
  );

  Serial.println("inputSetup() – Buttons bereit");
}

void inputLoop() {
  btnMenu.update();
  btnEnter.update();
}
