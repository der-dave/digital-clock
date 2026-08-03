// services/clock.h
// Uhr-Service: RTC-Tick, Sekundenanzeige, Doppelpunkt-Toggle

#pragma once

void onRtcTick();   // Callback für RTC – jede Sekunde
void clockSetup();
void clockLoop();
