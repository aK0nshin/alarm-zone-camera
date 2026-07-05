# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

Arduino firmware for a PIR motion-activated laser + pan-tilt camera tracker on an **Arduino Nano (ATmega328P)**, built with **PlatformIO** + **Arduino framework**. Uses an **nRF24L01** radio module (for future wireless communication) and two servos for a pan-tilt mount.

## Key Files

| File | Purpose |
|------|---------|
| `platformio.ini` | Build config — env `nanoatmega328`, AtmelAVR platform, Arduino framework |
| `src/main.ino` | Main sketch (also see `src/main.cpp` — currently identical copy) |
| `diagram.json` | Wokwi hardware simulation diagram |
| `wokwi.toml` | Wokwi firmware path config |
| `.claude/settings.json` | Claude Code plugin settings (C++17, no dynamic memory, -Os optimization) |
| `.vscode/c_cpp_properties.json` | Auto-generated include paths for AVR toolchain |

## Build & Simulation

| Action | Command |
|--------|---------|
| Build | `pio run` |
| Upload | `pio run --target upload` |
| Clean | `pio run --target clean` |
| Simulate in Wokwi | Open `diagram.json` in [wokwi.com](https://wokwi.com) — firmware loaded from `.pio/build/nanoatmega328/firmware.hex` |

## Hardware Pinout

| Pin | Function |
|-----|----------|
| D2 | PIR sensor output (INPUT) |
| D3 | Laser (OUTPUT) |
| D5 | Servo X (pan) |
| D6 | Servo Y (tilt) |
| D9 | nRF24L01 CE |
| D10 | nRF24L01 CSN |

## Architecture

- **Single-file sketch** (`src/main.ino`) — no modular separation yet.
- `setup()`: initializes Serial (115200), PIR/Laser pins, two servos (centered at 90°), and nRF24L01 radio. Runs a 3-second laser test.
- `loop()`: polls PIR sensor; on motion detected — turns on laser, sweeps servos to simulate camera tracking. On no motion — laser off, servos return to center.
- **Blocking delays** throughout (`delay()`). No RTOS or state machine.

## Constraints (from `.claude/settings.json`)

- **No dynamic memory allocation** — `allowDynamicMemory: false`
- **Optimization level:** `-Os`
- **C++ standard:** C++17 (per settings); note the compiler actually uses `gnu++11` (Arduino AVR default)
- Target MCU: ATmega328P at 16 MHz — **~2 KB SRAM, 32 KB flash**

## Dependencies

- `SPI` (built-in)
- `Servo` (built-in)
- `nrf24/RF24 @ ^1.4.11` (PlatformIO library manager)

## Notes

- `src/main.cpp` is a duplicate of `src/main.ino`. Remove one to avoid confusion.
- Serial output uses **Russian** strings — consider localization if needed.
- No tests exist. Wokwi simulation is the primary verification method.
- VS Code extension: `platformio.platformio-ide` is the recommended IDE.
