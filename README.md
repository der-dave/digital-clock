# digitaleUhr

Eine digitale Uhr auf Basis des **Wemos D1 Mini (ESP8266)** mit 7-Segment-Display, RTC-Modul, WLAN-Zeitsynchronisation und einem einfachen Menüsystem.
Claude AI von Anthropic half mir dabei, meine Ansprüche und Ideen umzusetzen.

---

## Hardware

| Komponente | Beschreibung |
|---|---|
| Wemos D1 Mini | Mikrocontroller (ESP8266) |
| TM1637 | 4-stelliges 7-Segment-Display mit Doppelpunkt |
| DS3231 | RTC-Modul mit Temperaturmessung |
| 2× Taster | Navigation (Menü / Bestätigen) |

### Pinbelegung

| Signal | GPIO | Wemos Pin |
|---|---|---|
| TM1637 CLK | 14 | D5 |
| TM1637 DIO | 0 | D3 |
| DS3231 SDA | 4 | D2 (I2C) |
| DS3231 SCL | 5 | D1 (I2C) |
| Button Menü | 12 | D6 |
| Button Enter | 13 | D7 |

---

## Features

- **Uhrzeitanzeige** mit sekündlich blinkendem Doppelpunkt, gesteuert über den 1-Hz-Interrupt des DS3231
- **NTP-Zeitsynchronisation** via WLAN bei jedem Start – danach wird das WLAN wieder getrennt
- **WLAN-Konfiguration** über WiFiManager-Captive-Portal (kein hardcodiertes Passwort nötig)
- **Temperaturanzeige** über den integrierten Sensor des DS3231
- **Helligkeitseinstellung** (0–7) mit persistenter Speicherung im EEPROM
- **Menüsystem** mit automatischem Rücksprung zur Uhr nach 5 Sekunden Inaktivität
- **Long-Press** auf Enter-Button springt jederzeit zur Uhr zurück

---

## Menüstruktur

```
Uhr (Standardanzeige)
│
└── [Enter kurz] → Hauptmenü
        │
        ├── hELL  → Helligkeit einstellen (Menü-Button zum Verstellen)
        ├── °C    → Temperaturanzeige
        ├──  IP   → WLAN zurücksetzen & Neustart
        │
        └── [Enter lang] → zurück zur Uhr
```

---

## Bibliotheken

Folgende Arduino-Bibliotheken werden in der jeweiligen Version benötigt: (❗wichtig und unbedingt beachten❗)

| Bibliothek | Version | Link |
|---|---|---|
| TM1637Display | 1.2.0 | [avishorp/TM1637](https://github.com/avishorp/TM1637) |
| ⚠️ DS3231-RTC | 1.1.0 | [hasenradball/DS3231-RTC](https://github.com/hasenradball/DS3231-RTC/releases/tag/v1.1.0) |
| WiFiManager | 2.0.17 | [tzapu/WiFiManager](https://github.com/tzapu/WiFiManager) |
| Preferences | 2.2.2 | [vshymanskyy/Preferences](https://github.com/vshymanskyy/Preferences) |

---

## Projektstruktur

```
src/
├── digitaleUhr.ino       – Einstiegspunkt (setup & loop)
├── globals.h / .cpp      – Globale Objekte & Pin-Definitionen
├── clock.h / .cpp        – RTC-Tick & Uhrzeitanzeige
├── display.h / .cpp      – Display-Funktionen, Menü-Callbacks
├── displayHelper.h       – Segment-Encoding, showTime(), showLabel()
├── pushButton.h / .cpp   – Button-Callbacks & Menüsteuerung
├── settings.h / .cpp     – EEPROM (Helligkeit)
├── wifi.h / .cpp         – WLAN, WiFiManager, NTP-Sync
└── lib/
    ├── Button.h           – Interrupt-basierte Button-Klasse (inkl. Long-Press)
    ├── Menu.h             – Generische Menü-Klasse (Zustandsautomat)
    └── RTC.h              – RTC-Klasse mit 1-Hz-Software-Timer
```

---

## Erstinbetriebnahme

1. Bibliotheken installieren (siehe oben)
2. Sketch auf den Wemos D1 Mini flashen
3. Beim ersten Start öffnet der Controller einen WLAN-Access-Point namens **`WILHELM 1`**
4. Mit dem Handy oder Laptop mit `WILHELM 1` verbinden
5. Im Browser öffnet sich automatisch das Konfigurationsportal
6. Heimnetzwerk auswählen und WLAN-Passwort eingeben
7. Nach erfolgreicher Verbindung synchronisiert sich die Uhr automatisch via NTP
8. WLAN wird danach wieder getrennt – die Uhr läuft offline weiter

> Die WLAN-Zugangsdaten bleiben dauerhaft gespeichert. Bei jedem weiteren Start verbindet sich der Controller automatisch und synchronisiert die Zeit.

### WLAN zurücksetzen

Im Menü den Punkt ` IP ` auswählen und mit Enter bestätigen. Der Controller löscht die gespeicherten WLAN-Daten und startet neu – das Konfigurationsportal öffnet sich automatisch.

---

## Lizenz

MIT License – feel free to use, modify and share.
