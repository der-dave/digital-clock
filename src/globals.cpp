// globals.cpp

#include <WiFiManager.h>
#include "globals.h"
#include "clock.h"    // onRtcTick
#include "display.h"  // enterBrightness, enterSetTime
#include "wifi.h"     // wifiResetAndRestart

Button        btnMenu(BTN_MENU);
Button        btnEnter(BTN_ENTER);
TM1637Display display(CLK, DIO);
RTC           rtc(RTC_INT_PIN, onRtcTick);
WiFiManager   wm;

MenuItem mainMenuItems[] = {
  { "hELL", enterBrightness },
  { "\xB0 C", showTemperature }, // \xB0 = °
  { " IP ", wifiResetAndRestart },
};

// get number of menu items
constexpr uint8_t MENU_ITEM_COUNT = sizeof(mainMenuItems) / sizeof(mainMenuItems[0]);

Menu menu(
  mainMenuItems, MENU_ITEM_COUNT, 
  &display, 
  nullptr,
  [](const char* label){ showLabel(display, label); },
  5000
);