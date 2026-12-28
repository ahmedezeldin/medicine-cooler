# Medicine Cooler

Firmware and design notes for a smart medicine-cooler prototype built for
**ENGG 1600 (Engineering Design), University of Lethbridge — Winter 2026**.

**Team:** Ahmed Ezeldin, Amr Alzyoud, Ebrahim Ali, Kamil Eldaw

The system monitors the storage temperature of temperature-sensitive
medication (e.g. insulin), shows it in real time, warns the user when it goes
out of range, and switches a cooling stage on and off automatically. The
intended medical storage range is **2 °C – 8 °C**.

## What this repo contains

- [`medicine_cooler/medicine_cooler.ino`](medicine_cooler/medicine_cooler.ino) —
  the ESP32 firmware (Arduino / C++).

## My contribution (Ahmed Ezeldin)

- Wrote the ESP32 firmware in this repo.
- Designed the enclosure: seven 3D-printed parts (insulated outer shell halves,
  inner liner, insulation cap, electronics box and lid, user lid) plus the
  insulation layout.
- Assembled the Peltier cooling stage and bench-tested the control electronics.
- Contributed to system architecture and component selection.

## Hardware

| Part | Connection |
|------|------------|
| ESP32 dev board | — |
| DS18B20 temperature sensor (OneWire) | data → GPIO 4, 4.7 kΩ pull-up between data and 3V3 |
| SSD1306 128×64 OLED (I²C, addr `0x3C`) | SDA → GPIO 21, SCL → GPIO 22 |
| 1-channel relay module | IN → GPIO 5 (switches the cooling stage) |
| Passive buzzer | signal → GPIO 18 |

### Cooling stage

- 12 V thermoelectric Peltier cooling kit + 12 V wall adapter
- Switched by the relay: `12V (+) → COM`, `NO → Peltier (+)`, `Peltier (–) → 12V (–)`

## Firmware behaviour

- Reads the DS18B20 every ~100 ms.
- If the temperature is above `tempCutoff` (default **20 °C**, a
  classroom-friendly demo value — see note below), it drives the relay ON and
  starts a buzzer pattern whose cadence gets faster the further over the cutoff
  it is. Otherwise the relay is OFF and the buzzer is silent.
- The OLED shows the title, current temperature, the cutoff, and
  `COOLING ON` / `OFF / SAFE`.

## Build

Arduino IDE with the **esp32** board package. Libraries:

- Adafruit GFX
- Adafruit SSD1306
- OneWire
- DallasTemperature

Open `medicine_cooler/medicine_cooler.ino`, select your ESP32 board, and upload.

## Status and results

This is a first-year design project. The team completed the physical assembly,
including the insulated enclosure and the Peltier cooling stage.

- **Control electronics:** sensing, OLED display, buzzer alarm and relay control
  were demonstrated by cooling the sensor in ice water and watching the state
  change. `tempCutoff` is set to 20 °C so this is easy to show at room
  temperature; it is a demo value, not a storage setting.
- **Cooling:** during final testing of the completed prototype, the cooling
  system reached approximately 15 °C. The 2–8 °C design target was not achieved.
  We suspect insulation was a factor, but did not isolate the cause.

It is a course prototype, not validated for storing medication.

---

Part of [ahmedezeldin.com](https://ahmedezeldin.com).
