# SMART-Konvice

### [EN]

An ESP32-based smart upgrade package for standard electric kettles. Using a waterproof temperature probe, an RTC module, a rotary encoder, a TFT display, and a stepper motor actuator, it lets you:

- **Monitor water temperature** in real time (°C)
- **Heat water to a target temperature** using preset or custom programs (40–95 °C)
- **Schedule boiling** for specific times of day (up to 8 schedules)
- **Keep accurate time** with a battery-backed DS3231 RTC module

### [CZ]

SMART Konvice je balíček vylepšení pro rychlovarné konvice založený na ESP32. Pomocí vodotěsného teplotního čidla, modulu RTC, rotačního enkodéru, TFT displeje a krokového motoru umožňuje:

- **Sledovat teplotu vody** v reálném čase (°C)
- **Ohřívat vodu na zvolenou teplotu** pomocí přednastavených nebo vlastních programů (40–95 °C)
- **Naplánovat vaření vody** na určitý čas (až 8 plánů)
- **Udržovat přesný čas** díky modulu DS3231 RTC se záložní baterií

---

## Table of Contents / Obsah

### [EN]

- [Project Structure](#project-structure--struktura-projektu)
- [Parts List](#parts-list--seznam-součástek)
- [Wiring Diagram](#wiring-diagram--schéma-zapojení)
- [How to Build It](#how-to-build-it--návod-na-sestavení)
- [Notes and Tips](#notes-and-tips--poznámky-a-tipy)
- [License](#license--licence)

### [CZ]

- [Struktura projektu](#project-structure--struktura-projektu)
- [Seznam součástek](#parts-list--seznam-součástek)
- [Schéma zapojení](#wiring-diagram--schéma-zapojení)
- [Návod na sestavení](#how-to-build-it--návod-na-sestavení)
- [Poznámky a tipy](#notes-and-tips--poznámky-a-tipy)
- [Licence](#license--licence)

---

## Project Structure / Struktura projektu

### [EN]

```text
SMART-Konvice/
├── 3d-model/
│   ├── 3rd-party-models.txt                 # Credits & links for reference/enclosure 3D models
│   ├── box/
│   │   ├── FreeCAD/
│   │   │   ├── 5vpsu.FCStd                  # 5V PSU reference model
│   │   │   ├── toastbox.FCStd               # Main control box CAD source
│   │   │   ├── toastboxdial.FCStd           # Rotary encoder knob CAD source
│   │   │   └── toastboxlid.FCStd            # Control box lid CAD source
│   │   └── print-ready/
│   │       ├── toastbox-Body.3mf            # Print-ready main enclosure
│   │       ├── toastboxdial-Body.3mf        # Print-ready rotary encoder knob
│   │       └── toastboxlid-Body.3mf         # Print-ready enclosure lid
│   └── motor/
│       ├── kettle-actuator-bottom.stl       # Actuator arm (bottom half)
│       ├── kettle-actuator-top.stl          # Actuator arm (top half)
│       └── motorstand.stl                   # Stepper motor stand
├── firmware/
│   ├── code/
│   │   └── main-fw.ino                      # Main ESP32 Arduino firmware
│   └── lib-configs/
│       └── TFT_eSPI/
│           └── User_Setup.h                 # TFT_eSPI driver & pin configuration for ST7789
├── ui-design/
│   └── ui_project.json                      # UI layout design project
├── LICENSE                                  # MIT License
└── README.md
```

### [CZ]

```text
SMART-Konvice/
├── 3d-model/
│   ├── 3rd-party-models.txt                 # Zdroje a odkazy na použité 3D modely třetích stran
│   ├── box/
│   │   ├── FreeCAD/
│   │   │   ├── 5vpsu.FCStd                  # Referenční model 5V zdroje
│   │   │   ├── toastbox.FCStd               # Zdrojový CAD model hlavní krabičky
│   │   │   ├── toastboxdial.FCStd           # Zdrojový CAD model kolečka enkodéru
│   │   │   └── toastboxlid.FCStd            # Zdrojový CAD model víka krabičky
│   │   └── print-ready/
│   │       ├── toastbox-Body.3mf            # Hlavní krabička připravená k tisku
│   │       ├── toastboxdial-Body.3mf        # Kolečko enkodéru připravené k tisku
│   │       └── toastboxlid-Body.3mf         # Víko krabičky připravené k tisku
│   └── motor/
│       ├── kettle-actuator-bottom.stl       # Spodní část mechanismu pro stisk tlačítka
│       ├── kettle-actuator-top.stl          # Horní část mechanismu pro stisk tlačítka
│       └── motorstand.stl                   # Stojánek pro krokový motor
├── firmware/
│   ├── code/
│   │   └── main-fw.ino                      # Hlavní Arduino firmware pro ESP32
│   └── lib-configs/
│       └── TFT_eSPI/
│           └── User_Setup.h                 # Konfigurace ovladače a pinů TFT_eSPI pro ST7789
├── ui-design/
│   └── ui_project.json                      # Návrh rozložení uživatelského rozhraní
├── LICENSE                                  # Licence MIT
└── README.md
```

---

## Parts List / Seznam součástek

### [EN]

#### Core Electronics

| Component | Qty | Link |
| --- | --- | --- |
| ESP32-DevKitV1 (30-pin, Micro USB) | 1 | [Vývojová deska ESP32-DevKitV1 30pin USB micro \| dratek.cz](https://dratek.cz/arduino-platforma/1581-esp-32s-esp32-esp8266-development-board-2.4ghz-dual-mode-wifi-bluetooth-antenna-module.html) |
| KY-040 Rotary Encoder with Push Button | 1 | [Keyes KY-040 Rotační encoder s tlačítkem \| LaskaKit](https://www.laskakit.cz/keyes-ky-040-rotacni-encoder-s-tlacitkem/#ratingTab) |
| Waterproof NTC 10K 1% 3950 Temperature Probe | 1 | [Vodotěsné čidlo teploty NTC Termistor 10K 1% 3950 \| LaskaKit](https://www.laskakit.cz/vodotesne-cidlo-teploty-2m-ntc-termistor-10k-1--3950/?variantId=22508) |
| 1.3" 240×240 IPS TFT Display (ST7789, SPI) | 1 | [1.3" 240x240 TFT IPS Barevný displej ST7789, SPI \| LaskaKit](https://www.laskakit.cz/1-3--240x240-tft-ips-barevny-displej-st7789--spi/) |
| DS3231 + AT24C32 I2C RTC Module | 1 | [RTC Hodiny reálného času s paměťovým modulem pro Arduino - DS3231 AT24C32 IIC \| dratek.cz](https://dratek.cz/arduino-platforma/1261-rtc-hodiny-realneho-casu-ds3231-at24c32-iic-pametovy-modul-pro-arduino.html) |
| 28BYJ-48 Stepper Motor + ULN2003A Driver Board | 1 | [Krokový motor s řadičem - 28BYJ-48 \| dratek.cz](https://dratek.cz/arduino-platforma/832-eses-krokovy-motor-driver-pro-jednodeskove-pocitace.html) |
| MB102 Breadboard Power Supply Module (5V PSU) | 1 | [Napájecí modul nepájivého pole MB102 \| dratek.cz](https://dratek.cz/arduino-platforma/5002-napajeci-modul-nepajiveho-pole-mb102.html) |

#### Additional Materials

- **10 kΩ Resistor** — pull-down resistor for the NTC thermistor voltage divider
- **Jumper wires / wiring and connectors** — to connect all modules
- **3D-printing filament** (e.g., PETG or PLA) — for the enclosure, dial, motor stand, and actuator parts
- **Mounting screws** — for securing the rotary encoder and enclosure components

### [CZ]

#### Základní elektronika

| Součástka | Počet | Odkaz |
| --- | --- | --- |
| ESP32-DevKitV1 (30 pinů, Micro USB) | 1 | [Vývojová deska ESP32-DevKitV1 30pin USB micro \| dratek.cz](https://dratek.cz/arduino-platforma/1581-esp-32s-esp32-esp8266-development-board-2.4ghz-dual-mode-wifi-bluetooth-antenna-module.html) |
| Rotační enkodér KY-040 s tlačítkem | 1 | [Keyes KY-040 Rotační encoder s tlačítkem \| LaskaKit](https://www.laskakit.cz/keyes-ky-040-rotacni-encoder-s-tlacitkem/#ratingTab) |
| Vodotěsné čidlo teploty NTC termistor 10K 1% 3950 | 1 | [Vodotěsné čidlo teploty NTC Termistor 10K 1% 3950 \| LaskaKit](https://www.laskakit.cz/vodotesne-cidlo-teploty-2m-ntc-termistor-10k-1--3950/?variantId=22508) |
| 1,3" 240×240 IPS TFT displej (ST7789, SPI) | 1 | [1.3" 240x240 TFT IPS Barevný displej ST7789, SPI \| LaskaKit](https://www.laskakit.cz/1-3--240x240-tft-ips-barevny-displej-st7789--spi/) |
| Modul RTC DS3231 + AT24C32 (I2C) | 1 | [RTC Hodiny reálného času s paměťovým modulem pro Arduino - DS3231 AT24C32 IIC \| dratek.cz](https://dratek.cz/arduino-platforma/1261-rtc-hodiny-realneho-casu-ds3231-at24c32-iic-pametovy-modul-pro-arduino.html) |
| Krokový motor 28BYJ-48 s řadičem ULN2003A | 1 | [Krokový motor s řadičem - 28BYJ-48 \| dratek.cz](https://dratek.cz/arduino-platforma/832-eses-krokovy-motor-driver-pro-jednodeskove-pocitace.html) |
| Napájecí modul MB102 (5V zdroj) | 1 | [Napájecí modul nepájivého pole MB102 \| dratek.cz](https://dratek.cz/arduino-platforma/5002-napajeci-modul-nepajiveho-pole-mb102.html) |

#### Další materiál

- **Rezistor 10 kΩ** — pull-down rezistor pro napěťový dělič NTC termistoru
- **Propojovací vodiče / dupont kabely a konektory** — pro propojení všech modulů
- **Filament pro 3D tisk** (např. PETG nebo PLA) — na krabičku, kolečko enkodéru, stojánek motoru a díly mechanismu
- **Šroubky** — pro upevnění rotačního enkodéru a dílů krabičky

---

## Wiring Diagram / Schéma zapojení

### [EN]

All pin assignments below match [`firmware/code/main-fw.ino`](firmware/code/main-fw.ino) and [`firmware/lib-configs/TFT_eSPI/User_Setup.h`](firmware/lib-configs/TFT_eSPI/User_Setup.h).

#### Power Distribution

- **5V rail (external PSU `+5V` / `-`):**
  - ESP32-DevKitV1 (`VIN` / `5V` and `GND`)
  - DS3231 RTC module (`VCC` and `GND`)
  - ULN2003A motor controller (`+` / `5V` and `-` / `GND`)
- **3.3V rail (ESP32 `3V3` pin):**
  - ST7789 TFT display (`VCC`)
  - KY-040 rotary encoder (`VCC` / `+`)
  - NTC 10K thermistor voltage divider
- **Common Ground:** Connect PSU `-` (`GND`), ESP32 `GND`, and all module `GND` pins together.

#### Pinout Table

| Module | Module Pin | Connected To | Power Rail | Code Definition |
| --- | --- | --- | --- | --- |
| **ST7789 TFT (SPI)** | `VCC` | ESP32 `3V3` | 3.3V | — |
| | `GND` | `GND` | — | — |
| | `SCL` (SCLK) | ESP32 `GPIO 23` | — | `TFT_SCLK 23` |
| | `SDA` (MOSI) | ESP32 `GPIO 16` | — | `TFT_MOSI 16` |
| | `RES` (RST) | ESP32 `GPIO 17` | — | `TFT_RST 17` |
| | `DC` | ESP32 `GPIO 4` | — | `TFT_DC 4` |
| | `BLK` (BL) | ESP32 `GPIO 2` | — | `TFT_BLK 2` |
| | `CS` *(if present)* | ESP32 `GPIO 13` | — | `TFT_CS 13` *(in `User_Setup.h`)* |
| **KY-040 Encoder** | `VCC` (`+`) | ESP32 `3V3` | 3.3V | — |
| | `GND` | `GND` | — | — |
| | `DT` | ESP32 `GPIO 19` | — | `ENC_DT 19` |
| | `CLK` | ESP32 `GPIO 18` | — | `ENC_CLK 18` |
| | `SW` | ESP32 `GPIO 5` | — | `ENC_SW 5` |
| **DS3231 RTC (I2C)** | `VCC` | PSU `+5V` | 5V | — |
| | `GND` | PSU `-` (`GND`) | — | — |
| | `SDA` | ESP32 `GPIO 21` | — | `IRC_SDA 21` |
| | `SCL` | ESP32 `GPIO 22` | — | `IRC_SCL 22` *(addr `0x68`)* |
| **ULN2003A Driver** | `+` (`5V`) | PSU `+5V` | 5V | — |
| | `-` (`GND`) | PSU `-` (`GND`) | — | — |
| | `IN1` | ESP32 `GPIO 26` | — | `MOT_1 26` |
| | `IN2` | ESP32 `GPIO 25` | — | `MOT_2 25` |
| | `IN3` | ESP32 `GPIO 33` | — | `MOT_3 33` |
| | `IN4` | ESP32 `GPIO 32` | — | `MOT_4 32` |
| **28BYJ-48 Motor** | 5-pin plug | ULN2003A socket | — | — |
| **NTC 10K Thermistor** | Lead 1 | ESP32 `3V3` | 3.3V | — |
| | Lead 2 | Split to `D35` & `10 kΩ → GND` | — | `termPin = 35` |

> **Note on `User_Setup.h`:** `TFT_MISO` is defined as `GPIO 12` in [`User_Setup.h`](firmware/lib-configs/TFT_eSPI/User_Setup.h), though standard 1.3" 7-pin ST7789 SPI modules do not have a MISO pin (or a CS pin). Leave `MISO`/`CS` unconnected if your display does not expose them.

#### Connection Diagram

```mermaid
flowchart LR
    PSU["5V PSU (+5V / GND)"]

    subgraph ESP["ESP32-DevKitV1 (30-pin)"]
        E_VIN["VIN (5V)"]
        E_3V3["3V3"]
        E_GND["GND"]
        E_DISP["GPIO 23, 16, 17, 4, 2, 13"]
        E_ENC["GPIO 19, 18, 5"]
        E_I2C["GPIO 21, 22"]
        E_MOT["GPIO 26, 25, 33, 32"]
        E_ADC["GPIO 35 (D35)"]
    end

    TFT["ST7789 1.3in TFT (3.3V)"]
    ENC["KY-040 Encoder (3.3V)"]
    RTC["DS3231 RTC (5V, 0x68)"]
    DRV["ULN2003A Driver (5V)"]
    MOT["28BYJ-48 Stepper Motor"]
    THERM["NTC 10K 3950 Thermistor"]
    SPLIT["Split Node"]
    RES["10k Ohm Resistor"]

    PSU -->|"+5V"| E_VIN
    PSU -->|"+5V"| RTC
    PSU -->|"+5V"| DRV
    PSU -->|"GND (common)"| E_GND
    PSU -->|"GND"| RTC
    PSU -->|"GND"| DRV

    E_3V3 -->|"3.3V"| TFT
    E_3V3 -->|"3.3V"| ENC
    E_3V3 -->|"3.3V"| THERM

    E_DISP -->|"SCLK:23, MOSI:16, RST:17, DC:4, BLK:2, CS:13"| TFT
    E_ENC -->|"DT:19, CLK:18, SW:5"| ENC
    E_I2C -->|"SDA:21, SCL:22"| RTC
    E_MOT -->|"IN1:26, IN2:25, IN3:33, IN4:32"| DRV
    DRV -->|"5-pin connector"| MOT

    THERM --> SPLIT
    SPLIT -->|"(1) Signal"| E_ADC
    SPLIT -->|"(2)"| RES
    RES -->|"GND"| E_GND
```

#### Thermistor Voltage Divider

The NTC 10K thermistor is wired as a voltage divider powered from `3V3` so the firmware (`Read_NTC10k()`) can calculate resistance and convert it to °C using the Beta formula (β = 3950):

```text
3V3 ──► [ NTC 10K Thermistor ] ──► SPLIT ──┬── (1) ──► ESP32 D35 (GPIO 35)
                                           │
                                           └── (2) ──► [ 10 kΩ Resistor ] ──► GND
```

### [CZ]

Veškeré přiřazení pinů níže odpovídá souborům [`firmware/code/main-fw.ino`](firmware/code/main-fw.ino) a [`firmware/lib-configs/TFT_eSPI/User_Setup.h`](firmware/lib-configs/TFT_eSPI/User_Setup.h).

#### Napájení

- **5V větev (externí zdroj `+5V` / `-`):**
  - ESP32-DevKitV1 (`VIN` / `5V` a `GND`)
  - Modul RTC DS3231 (`VCC` a `GND`)
  - Řadič motoru ULN2003A (`+` / `5V` a `-` / `GND`)
- **3,3V větev (pin `3V3` na ESP32):**
  - TFT displej ST7789 (`VCC`)
  - Rotační enkodér KY-040 (`VCC` / `+`)
  - Napěťový dělič NTC 10K termistoru
- **Společná zem:** Propojte `-` (`GND`) zdroje, `GND` na ESP32 a všechny piny `GND` na ostatních modulech.

#### Tabulka zapojení pinů

| Modul | Pin modulu | Připojeno k | Napájení | Definice v kódu |
| --- | --- | --- | --- | --- |
| **ST7789 TFT (SPI)** | `VCC` | ESP32 `3V3` | 3,3V | — |
| | `GND` | `GND` | — | — |
| | `SCL` (SCLK) | ESP32 `GPIO 23` | — | `TFT_SCLK 23` |
| | `SDA` (MOSI) | ESP32 `GPIO 16` | — | `TFT_MOSI 16` |
| | `RES` (RST) | ESP32 `GPIO 17` | — | `TFT_RST 17` |
| | `DC` | ESP32 `GPIO 4` | — | `TFT_DC 4` |
| | `BLK` (BL) | ESP32 `GPIO 2` | — | `TFT_BLK 2` |
| | `CS` *(pokud je přítomen)* | ESP32 `GPIO 13` | — | `TFT_CS 13` *(v `User_Setup.h`)* |
| **Enkodér KY-040** | `VCC` (`+`) | ESP32 `3V3` | 3,3V | — |
| | `GND` | `GND` | — | — |
| | `DT` | ESP32 `GPIO 19` | — | `ENC_DT 19` |
| | `CLK` | ESP32 `GPIO 18` | — | `ENC_CLK 18` |
| | `SW` | ESP32 `GPIO 5` | — | `ENC_SW 5` |
| **DS3231 RTC (I2C)** | `VCC` | Zdroj `+5V` | 5V | — |
| | `GND` | Zdroj `-` (`GND`) | — | — |
| | `SDA` | ESP32 `GPIO 21` | — | `IRC_SDA 21` |
| | `SCL` | ESP32 `GPIO 22` | — | `IRC_SCL 22` *(adresa `0x68`)* |
| **Řadič ULN2003A** | `+` (`5V`) | Zdroj `+5V` | 5V | — |
| | `-` (`GND`) | Zdroj `-` (`GND`) | — | — |
| | `IN1` | ESP32 `GPIO 26` | — | `MOT_1 26` |
| | `IN2` | ESP32 `GPIO 25` | — | `MOT_2 25` |
| | `IN3` | ESP32 `GPIO 33` | — | `MOT_3 33` |
| | `IN4` | ESP32 `GPIO 32` | — | `MOT_4 32` |
| **Motor 28BYJ-48** | 5pin konektor | Patice na ULN2003A | — | — |
| **Termistor NTC 10K** | Vývod 1 | ESP32 `3V3` | 3,3V | — |
| | Vývod 2 | Rozbočení na `D35` a `10 kΩ → GND` | — | `termPin = 35` |

> **Poznámka k `User_Setup.h`:** `TFT_MISO` je v [`User_Setup.h`](firmware/lib-configs/TFT_eSPI/User_Setup.h) definován jako `GPIO 12`, běžné 7pinové 1,3" ST7789 SPI moduly však pin MISO (ani CS) nemají. Pokud je váš displej nemá vyvedené, nechte `MISO`/`CS` nezapojené.

#### Schéma propojení

```mermaid
flowchart LR
    PSU["5V zdroj (+5V / GND)"]

    subgraph ESP["ESP32-DevKitV1 (30 pinů)"]
        E_VIN["VIN (5V)"]
        E_3V3["3V3"]
        E_GND["GND"]
        E_DISP["GPIO 23, 16, 17, 4, 2, 13"]
        E_ENC["GPIO 19, 18, 5"]
        E_I2C["GPIO 21, 22"]
        E_MOT["GPIO 26, 25, 33, 32"]
        E_ADC["GPIO 35 (D35)"]
    end

    TFT["ST7789 1,3in TFT (3,3V)"]
    ENC["Enkodér KY-040 (3,3V)"]
    RTC["DS3231 RTC (5V, 0x68)"]
    DRV["Řadič ULN2003A (5V)"]
    MOT["Krokový motor 28BYJ-48"]
    THERM["Termistor NTC 10K 3950"]
    SPLIT["Rozbočení"]
    RES["Rezistor 10 kΩ"]

    PSU -->|"+5V"| E_VIN
    PSU -->|"+5V"| RTC
    PSU -->|"+5V"| DRV
    PSU -->|"GND (společná)"| E_GND
    PSU -->|"GND"| RTC
    PSU -->|"GND"| DRV

    E_3V3 -->|"3,3V"| TFT
    E_3V3 -->|"3,3V"| ENC
    E_3V3 -->|"3,3V"| THERM

    E_DISP -->|"SCLK:23, MOSI:16, RST:17, DC:4, BLK:2, CS:13"| TFT
    E_ENC -->|"DT:19, CLK:18, SW:5"| ENC
    E_I2C -->|"SDA:21, SCL:22"| RTC
    E_MOT -->|"IN1:26, IN2:25, IN3:33, IN4:32"| DRV
    DRV -->|"5pin konektor"| MOT

    THERM --> SPLIT
    SPLIT -->|"(1) Signál"| E_ADC
    SPLIT -->|"(2)"| RES
    RES -->|"GND"| E_GND
```

#### Napěťový dělič termistoru

Termistor NTC 10K je zapojen jako napěťový dělič napájený z `3V3`, aby mohl firmware (`Read_NTC10k()`) vypočítat jeho odpor a převést jej na °C pomocí Beta vzorce (β = 3950):

```text
3V3 ──► [ Termistor NTC 10K ] ──► ROZBOČENÍ ──┬── (1) ──► ESP32 D35 (GPIO 35)
                                              │
                                              └── (2) ──► [ Rezistor 10 kΩ ] ──► GND
```

---

## How to Build It / Návod na sestavení

### [EN]

#### 1. 3D Printing

Print the enclosure and actuator parts from `3d-model/`:

- **Control box (print-ready `.3mf` files):**
  - [`3d-model/box/print-ready/toastbox-Body.3mf`](3d-model/box/print-ready/toastbox-Body.3mf) — main housing
  - [`3d-model/box/print-ready/toastboxlid-Body.3mf`](3d-model/box/print-ready/toastboxlid-Body.3mf) — lid
  - [`3d-model/box/print-ready/toastboxdial-Body.3mf`](3d-model/box/print-ready/toastboxdial-Body.3mf) — knob for the KY-040 rotary encoder
  - *(Source CAD files are available in [`3d-model/box/FreeCAD/`](3d-model/box/FreeCAD/) if you need to adjust dimensions for your hardware.)*
- **Kettle motor actuator (`.stl` files):**
  - [`3d-model/motor/motorstand.stl`](3d-model/motor/motorstand.stl) — motor stand
  - [`3d-model/motor/kettle-actuator-bottom.stl`](3d-model/motor/kettle-actuator-bottom.stl) — bottom actuator part
  - [`3d-model/motor/kettle-actuator-top.stl`](3d-model/motor/kettle-actuator-top.stl) — top actuator part
- **Optional third-party motor & driver case:**
  - [Stepper Motor + Board case on MakerWorld](https://makerworld.com/en/models/3067310-stepper-motor-board-case?from=search#profileId-3452551) *(see [`3d-model/3rd-party-models.txt`](3d-model/3rd-party-models.txt) for all third-party credits)*

#### 2. Wiring & Assembly

1. **Wire the electronics** following the [Wiring Diagram](#wiring-diagram--schéma-zapojení) above. Double-check that:
   - Only the **ESP32 (`VIN`)**, **DS3231 RTC**, and **ULN2003A driver** receive **5V** from the PSU.
   - The **ST7789 display**, **KY-040 encoder**, and **NTC thermistor divider** are powered from **3.3V**.
   - All grounds share a common `GND` connection.
2. **Mount components in the control box:** Install the ESP32, PSU, DS3231 RTC, ULN2003A board (or mount it externally in the MakerWorld case), ST7789 display, and KY-040 rotary encoder with the printed dial.
3. **Assemble the motor actuator:** Mount the 28BYJ-48 stepper motor to `motorstand.stl` and attach the `kettle-actuator-bottom.stl` / `kettle-actuator-top.stl` pieces so that a **-30°** rotation pushes the kettle power switch down and a **+30°** rotation returns it.
4. **Place the temperature probe:** Route the waterproof NTC 10K probe so its tip sits securely inside the kettle water while keeping cables away from hot surfaces.
5. **Close the enclosure** with `toastboxlid-Body.3mf`.

#### 3. Firmware Setup & Flashing

1. **Install Arduino IDE** and add ESP32 board support (select **DOIT ESP32 DEVKIT V1** or equivalent 30-pin ESP32 board).
2. **Install the required libraries** via the Arduino Library Manager:
   - `TFT_eSPI` (by Bodmer)
   - `Adafruit GFX Library`
   - `AiEsp32RotaryEncoder` *(included at the top of `main-fw.ino`)*
   - `Wire` *(built into the ESP32 core)*
3. **Apply the TFT_eSPI configuration:**
   - Copy [`firmware/lib-configs/TFT_eSPI/User_Setup.h`](firmware/lib-configs/TFT_eSPI/User_Setup.h) over the `User_Setup.h` inside your Arduino `libraries/TFT_eSPI/` directory.
   - This enables `ST7789_DRIVER`, `240×240` resolution, SPI frequency (`27 MHz`), and the ESP32 pin mapping used by this project.
4. **Upload the firmware:**
   - Open [`firmware/code/main-fw.ino`](firmware/code/main-fw.ino) in Arduino IDE.
   - Connect the ESP32 via Micro USB, choose the right COM/tty port, and click **Upload**.
5. **Set the RTC time:**
   - Once powered on, navigate to **Settings → Time** on the device using the rotary encoder to set the current hour and minute on the DS3231 (alternatively, uncomment `setDS3231time(...)` in `setup()` for a one-time set).

#### 4. Usage & Controls

Navigate with the KY-040 rotary encoder (rotate to move selection/adjust values, press to confirm/select):

- **Home Screen:** Displays the current RTC time (`HH:MM` with blinking colon) and four menu buttons: `Temp Monitor`, `Programs`, `Schedules`, and `Settings`.
- **Temp Monitor:** Shows live water temperature (°C) and a progress bar (0–100 °C). Rotate or press the button to return home.
- **Programs:** 8 target temperature slots (defaults: `95 °C`, `75 °C`, `50 °C`; remaining slots show `+`).
  - Select a configured slot to start brewing to that temperature.
  - Select `+` to add a new program (`40–95 °C`).
  - Use **Delete Mode** to clear a slot.
- **Schedules:** 8 scheduled brewing slots (defaults: `10:00 @ 70 °C ON`, `14:53 @ 85 °C OFF`, `19:00 @ 75 °C ON`).
  - Select `+` to set temperature (`40–95 °C`) and time (10-minute increments).
  - Select an existing slot to toggle it **ON/OFF**.
  - Use **Delete Mode** to remove a schedule.
- **Brewing:** Automatically rotates the motor **-30°** to turn the kettle on, tracks live temperature and progress, and rotates **+30°** to release once the target temperature is reached (or when you press the encoder button to cancel).
- **Settings:** Set the DS3231 RTC clock (`HH:MM`).

### [CZ]

#### 1. 3D tisk

Vytiskněte díly krabičky a mechanismu ze složky `3d-model/`:

- **Ovládací krabička (soubory `.3mf` připravené k tisku):**
  - [`3d-model/box/print-ready/toastbox-Body.3mf`](3d-model/box/print-ready/toastbox-Body.3mf) — hlavní tělo krabičky
  - [`3d-model/box/print-ready/toastboxlid-Body.3mf`](3d-model/box/print-ready/toastboxlid-Body.3mf) — víko
  - [`3d-model/box/print-ready/toastboxdial-Body.3mf`](3d-model/box/print-ready/toastboxdial-Body.3mf) — kolečko pro rotační enkodér KY-040
  - *(Zdrojové soubory CAD jsou ve složce [`3d-model/box/FreeCAD/`](3d-model/box/FreeCAD/) pro případ, že potřebujete upravit rozměry pro své součástky.)*
- **Mechanismus krokového motoru pro konvici (soubory `.stl`):**
  - [`3d-model/motor/motorstand.stl`](3d-model/motor/motorstand.stl) — stojánek motoru
  - [`3d-model/motor/kettle-actuator-bottom.stl`](3d-model/motor/kettle-actuator-bottom.stl) — spodní díl táhla/páčky
  - [`3d-model/motor/kettle-actuator-top.stl`](3d-model/motor/kettle-actuator-top.stl) — horní díl táhla/páčky
- **Volitelná krabička třetí strany pro motor a řadič:**
  - [Stepper Motor + Board case na MakerWorld](https://makerworld.com/en/models/3067310-stepper-motor-board-case?from=search#profileId-3452551) *(všechny zdroje modelů třetích stran najdete v [`3d-model/3rd-party-models.txt`](3d-model/3rd-party-models.txt))*

#### 2. Zapojení a montáž

1. **Zapojte elektroniku** podle [Schématu zapojení](#wiring-diagram--schéma-zapojení) výše. Zkontrolujte, že:
   - Pouze **ESP32 (`VIN`)**, **DS3231 RTC** a **řadič ULN2003A** dostávají **5 V** ze zdroje.
   - **Displej ST7789**, **enkodér KY-040** a **dělič NTC termistoru** jsou napájeny z **3,3 V**.
   - Všechny země jsou spojeny do společné `GND`.
2. **Umístěte součástky do krabičky:** Namontujte ESP32, 5V zdroj, DS3231 RTC, desku ULN2003A (nebo ji umístěte externě do krabičky z MakerWorldu), displej ST7789 a rotační enkodér KY-040 s vytištěným kolečkem.
3. **Sestavte mechanismus motoru:** Připevněte krokový motor 28BYJ-48 na `motorstand.stl` a nasaďte díly `kettle-actuator-bottom.stl` / `kettle-actuator-top.stl` tak, aby otočení o **-30°** stlačilo vypínač konvice a otočení o **+30°** jej vrátilo zpět.
4. **Umístěte teplotní čidlo:** Veďte vodotěsný NTC 10K termistor tak, aby jeho špička bezpečně dosahovala do vody v konvici a kabel se nedotýkal horkých povrchů.
5. **Uzavřete krabičku** víkem `toastboxlid-Body.3mf`.

#### 3. Nastavení a nahrání firmwaru

1. **Nainstalujte Arduino IDE** a přidejte podporu desek ESP32 (vyberte **DOIT ESP32 DEVKIT V1** nebo obdobnou 30pinovou desku ESP32).
2. **Nainstalujte potřebné knihovny** přes Správce knihoven v Arduino IDE:
   - `TFT_eSPI` (od Bodmera)
   - `Adafruit GFX Library`
   - `AiEsp32RotaryEncoder` *(vložená na začátku `main-fw.ino`)*
   - `Wire` *(součást jádra ESP32)*
3. **Použijte konfiguraci TFT_eSPI:**
   - Zkopírujte [`firmware/lib-configs/TFT_eSPI/User_Setup.h`](firmware/lib-configs/TFT_eSPI/User_Setup.h) přes soubor `User_Setup.h` ve složce Arduino `libraries/TFT_eSPI/`.
   - Tím se aktivuje ovladač `ST7789_DRIVER`, rozlišení `240×240`, frekvence SPI (`27 MHz`) a mapování pinů ESP32 použité v tomto projektu.
4. **Nahrajte firmware:**
   - Otevřete [`firmware/code/main-fw.ino`](firmware/code/main-fw.ino) v Arduino IDE.
   - Připojte ESP32 přes Micro USB, vyberte správný COM/tty port a klikněte na **Nahrát (Upload)**.
5. **Nastavte čas na RTC modulu:**
   - Po zapnutí přejděte na zařízení do **Settings → Time** a pomocí rotačního enkodéru nastavte aktuální hodinu a minutu na DS3231 (případně pro jednorázové nastavení odkomentujte `setDS3231time(...)` ve funkci `setup()`).

#### 4. Použití a ovládání

Ovládání probíhá rotačním enkodérem KY-040 (otáčením se pohybujete / měníte hodnoty, stisknutím potvrzujete):

- **Úvodní obrazovka (Home):** Zobrazuje aktuální čas z RTC (`HH:MM` s blikající dvojtečkou) a čtyři tlačítka: `Temp Monitor`, `Programs`, `Schedules` a `Settings`.
- **Sledování teploty (Temp Monitor):** Zobrazuje aktuální teplotu vody (°C) a ukazatel průběhu (0–100 °C). Otočením nebo stiskem tlačítka se vrátíte na úvodní obrazovku.
- **Programy (Programs):** 8 pozic pro cílovou teplotu (výchozí: `95 °C`, `75 °C`, `50 °C`; prázdné pozice zobrazují `+`).
  - Výběrem nastavené pozice spustíte ohřev na danou teplotu.
  - Výběrem `+` přidáte nový program (`40–95 °C`).
  - Pomocí **Delete Mode** můžete pozici vymazat.
- **Plány (Schedules):** 8 pozic pro naplánované vaření (výchozí: `10:00 @ 70 °C ON`, `14:53 @ 85 °C OFF`, `19:00 @ 75 °C ON`).
  - Výběrem `+` nastavíte teplotu (`40–95 °C`) a čas (po 10 minutách).
  - Výběrem existujícího plánu přepnete jeho stav **ON/OFF**.
  - Pomocí **Delete Mode** můžete plán odstranit.
- **Vaření (Brewing):** Automaticky otočí motor o **-30°** pro zapnutí konvice, sleduje aktuální teplotu a průběh, a po dosažení cílové teploty (nebo po stisku tlačítka pro zrušení) otočí motor o **+30°** zpět.
- **Nastavení (Settings):** Nastavení času na RTC hodinách DS3231 (`HH:MM`).

---

## Notes and Tips / Poznámky a tipy

### [EN]

- **Serial Debugging (`115200` baud):** The firmware prints the averaged temperature reading to Serial. Sending `0`–`4` followed by Enter switches screens; sending a larger integer rotates the stepper motor by that many degrees for calibration.
- **Display Backlight (`BLK`):** The firmware defines `TFT_BLK 2`, so connect the display's `BLK` pin to `GPIO 2` (or tie it to `3V3` if you prefer an always-on backlight and don't drive it in software).
- **Motor Polarity & Angle:** If your kettle's switch moves in the opposite direction or needs a different travel angle, adjust `-30` / `30` in `startBrewing()` and `stopBrewing()` in [`firmware/code/main-fw.ino`](firmware/code/main-fw.ino).
- **Volatility:** Custom programs and schedules are stored in RAM (initialized in `setup()`), so they reset to defaults on power loss.
- **Safety:** This project interfaces with an external **5V DC supply** and a mechanical switch actuator—avoid modifying the kettle's internal mains wiring. Keep low-voltage electronics dry and away from steam.

### [CZ]

- **Ladění přes sériovou linku (`115200` baud):** Firmware vypisuje průměrovanou naměřenou teplotu na sériový port. Odesláním čísla `0`–`4` a Enteru přepnete obrazovku; odesláním většího celého čísla otočíte krokovým motorem o daný počet stupňů pro kalibraci.
- **Podsvícení displeje (`BLK`):** Firmware definuje `TFT_BLK 2`, takže připojte pin `BLK` displeje na `GPIO 2` (nebo přímo na `3V3`, pokud chcete podsvícení trvale zapnuté bez řízení softwarem).
- **Směr a úhel motoru:** Pokud se vypínač vaší konvice pohybuje opačným směrem nebo vyžaduje jiný zdvih, upravte hodnoty `-30` / `30` ve funkcích `startBrewing()` a `stopBrewing()` v souboru [`firmware/code/main-fw.ino`](firmware/code/main-fw.ino).
- **Uložení dat:** Vlastní programy a plány jsou uloženy pouze v RAM (inicializují se v `setup()`), takže se po odpojení napájení vrátí do výchozího stavu.
- **Bezpečnost:** Tento projekt využívá externí **5V DC zdroj** a mechanické ovládání vypínače — nezasahujte do vnitřních síťových rozvodů konvice. Nízkonapěťovou elektroniku udržujte v suchu a mimo přímou páru.

---

## License / Licence

### [EN]

This project is licensed under the [MIT License](LICENSE). Third-party 3D models retain their respective authors' terms as listed in [`3d-model/3rd-party-models.txt`](3d-model/3rd-party-models.txt).

### [CZ]

Tento projekt je licencován pod [licencí MIT](LICENSE). 3D modely třetích stran podléhají licenčním podmínkám svých autorů uvedených v souboru [`3d-model/3rd-party-models.txt`](3d-model/3rd-party-models.txt).
