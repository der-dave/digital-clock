// globals.h
// Externe Deklarationen aller globalen Objekte
// Definitionen in globals.cpp

#pragma once
#include <TM1637Display.h>
#include <WiFiManager.h>
#include "config.h"
#include "displayHelper.h"
#include "src/lib/Button.h"
#include "src/lib/Menu.h"
#include "src/lib/RTC.h"
#include "src/lib/Marquee.h"

extern TM1637Display display;
extern RTC           rtc;
extern Button        btnMenu;
extern Button        btnEnter;
extern Menu          menu;
extern WiFiManager   wm;
extern MenuItem      mainMenuItems[];
extern Marquee       marquee;
