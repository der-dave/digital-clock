// hal/display.h
// Hardware Abstraction Layer – TM1637 Display
// Menü-Callbacks und Display-Funktionen

#pragma once

void displaySetup();
void displayLoop();

// Menü-Callbacks
void enterBrightness();
void showBrightness();
void brightnessUp();
void showTemperature();

// Blockierende Textausgabe – scrollt bei >4 Zeichen, sonst statisch
void showMessage(const char* text, uint8_t loops = 1);

// Wie showMessage(), bricht aber bei Enter ab. true = Enter gedrückt
bool showMessageAbortable(const char* text, uint8_t loops = 1);