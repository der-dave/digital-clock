// pushButton.cpp

#include "globals.h"
#include "display.h"
#include "pushButton.h"

void pushButtonSetup() {
  Serial.println("pushButton.cpp - pushButtonSetup()");

  btnMenu.begin(
    // Kurzer Druck
    []() {
      Serial.println("[btnMenu] kurzer Druck");
      if (menu.getState() == MenuState::SUBMENU &&
          menu.getCurrentIdx() == 0) {  // 0 = Helligkeit
        brightnessUp();
        menu.resetTimeout();  // reset timout menü rücksprung
      } else {
        menu.onNext();
      }
    },
    // Loslassen
    []() {
      Serial.println("[btnMenu] losgelassen");
    },
    // Langer Druck
    []() {
      Serial.println("[btnMenu] langer Druck");
    }
  );

  btnEnter.begin(
    // Kurzer Druck
    []() {
      Serial.println("[btnEnter] kurzer Druck");
      menu.onConfirm();
    },
    // Loslassen
    []() {
      Serial.println("[btnEnter] losgelassen");
    },
    // Langer Druck → zurück zur Uhr
    []() {
      Serial.println("[btnEnter] langer Druck → returnToClock");
      menu.returnToClock();
    }
  );
}

void pushButtonLoop() {
  btnMenu.update();
  btnEnter.update();
}