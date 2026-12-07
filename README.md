# CPP_Thesis_Library

A lightweight C++ library collection for microcontroller and thesis projects. It has two header-only libraries (`Wrap_Library` and `Math_Library`) plus a small Python script (`fetch_lib.py`) if you only want to pull specific headers instead of downloading everything.

Before you run anything, open `fetch_lib.py` and `requirements.txt` first. The code is 100% open source and only uses built-in Python 3 standard libraries (`urllib`, `argparse`, `pathlib`), so you can check line by line na walang virus or hidden script inside.

## How to Install

You can either download this repo manually as a ZIP and copy `Wrap_Library` or `Math_Library` into your `Arduino/libraries/` folder, or run the commands below to pull only the files your board needs:

```bash
curl -sLO https://raw.githubusercontent.com/glzzjhn-byte/CPP_Thesis_Library/main/fetch_lib.py
```

```bash
# Check available libraries, math modules, and MCU targets
python fetch_lib.py --list

# Pull only trig and filters for Arduino Uno / AVR (automatically sets fixed-point mode)
python fetch_lib.py --lib math --modules trig,filters --mcu avr --arduino --out ./Arduino/libraries/NanoMath

# Pull only trig for ESP32 (float32 mode, skips unused headers)
python fetch_lib.py --lib math --modules trig --mcu esp32 --out ./src/nanomath

# Pull Wrap_Library for Arduino IDE or PlatformIO
python fetch_lib.py --lib wrap --arduino --out ./Arduino/libraries/Wrap_Library

# Or edit requirements.txt and pull based on your manifest
python fetch_lib.py --from-file requirements.txt --out ./libs
```

## Libraries Included

### 1. Wrap_Library (`Wrap_Library/`)
A C++20 wrapper that handles API/function calls, error checking, exception catching, and logging in one call so you don't have to write manual `if` checks and connection/status handling every time. It comes with built-in validators (`httpOk` for HTTP status codes, `zeroIsOk`, `notNull`, `nonNegative`, and `alwaysOk`) and records the exact file and line number where a call failed.

See [Wrap_Library/README.md](Wrap_Library/README.md) for setup and usage.

### 2. Math_Library / NanoMath (`Math_Library/`)
A compact, zero-heap C++11 math library made to fit small microcontrollers (8-bit AVR up to 32-bit ESP32, STM32, and RP2040). Instead of pulling heavy `<cmath>` code, you can include only the math parts you need: fixed-point arithmetic, fast trig/roots, or control filters.

See [Math_Library/README.md](Math_Library/README.md) for the list of functions and which method to call for each math operation.

## Repository Layout

```text
CPP_Thesis_Library/
├── Wrap_Library/          # C++20 API wrapper + library.properties + requirements.txt
├── Math_Library/          # C++11 NanoMath headers (src/), examples/, library.properties, requirements.txt
├── fetch_lib.py           # Open-source Python 3 selective puller
├── requirements.txt       # Example manifest for selective pulls
└── README.md
```
