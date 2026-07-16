// globals.h

#pragma once
#include <TM1637Display.h>
#include <WiFiManager.h>
#include "lib/Button.h"
#include "lib/Menu.h"
#include "lib/RTC.h"
#include "displayHelper.h"

// ── Pin-Definitionen ──────────────────────────────────────────────────────────
#define CLK 14          // pin 14 / D5  TM1637
#define DIO 0           // pin  0 / D3  TM1637
#define BTN_MENU  12    // pin 12 / D6  menu / left button
#define BTN_ENTER 13    // pin 13 / D7  enter / right button

// ── Externe Objekte – definiert in globals.cpp ────────────────────────────────
extern TM1637Display display;
extern RTC           rtc;
extern Button        btnMenu;
extern Button        btnEnter;
extern Menu          menu;
extern WiFiManager   wm;

// Menüeinträge müssen ebenfalls sichtbar sein
extern MenuItem mainMenuItems[];