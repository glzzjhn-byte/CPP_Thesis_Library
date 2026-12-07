# CPP_Thesis_Library

A lightweight C++ library monorepo built for embedded systems and thesis projects:

1. **`Wrap_Library/`** — Header-only **C++20** API wrapper (`wrap::Result<T>`, `WRAP_CALL`, `WRAP_TRY`, return-value validators, and `std::source_location` error logging).
2. **`Math_Library/` (NanoMath)** — Ultra-compact, zero-heap, zero-STL **C++11** microcontroller math library (`fixed` Q16.16/Q15, `trig` 130 B LUT + 14-step CORDIC `atan2` + fast `inv_sqrt`, and `filters` PID / 1D Kalman / EMA).
3. **`fetch_lib.py`** — Mini Python 3 selective puller (stdlib-only) that downloads **only the specific headers you request** from GitHub and adapts NanoMath to your target MCU (`avr`, `esp32`, `stm32`, `rp2040`, or `auto`).

---

## Instant IDE Setup (Arduino IDE / PlatformIO)

### Option A: Copy Full Library
- **Wrap_Library**: Copy `Wrap_Library/` into `Arduino/libraries/Wrap_Library` (includes `library.properties`). Requires a C++20-enabled core.
- **NanoMath**: Copy `Math_Library/` into `Arduino/libraries/NanoMath` (includes `library.properties`). Works on 8-bit AVR (Uno/Nano) and 32-bit MCUs out of the box.

### Option B: Pull Only Specific Modules with `fetch_lib.py`
Because GitHub only serves static files, `fetch_lib.py` runs locally on your machine using Python 3's built-in `urllib` to fetch only the headers you need from raw GitHub URLs and generate `nm_user_config.hpp` + a minimal `nanomath.hpp`.

One-liner to download the puller directly from GitHub:
```bash
curl -sLO https://raw.githubusercontent.com/glzzjhn-byte/CPP_Thesis_Library/main/fetch_lib.py
```

Examples:
```bash
# List all available libraries, modules, and MCU profiles
python fetch_lib.py --list

# Pull ONLY trig + filters for Arduino Uno (AVR -> automatically enables Q16.16 + pulls nm_fixed.hpp)
python fetch_lib.py --lib math --modules trig,filters --mcu avr --arduino --out ./Arduino/libraries/NanoMath

# Pull ONLY trig for ESP32 (float32 mode, skips nm_fixed.hpp and nm_filters.hpp)
python fetch_lib.py --lib math --modules trig --mcu esp32 --out ./src/nanomath

# Pull Wrap_Library for Arduino IDE / PlatformIO
python fetch_lib.py --lib wrap --arduino --out ./Arduino/libraries/Wrap_Library

# Pull from a requirements.txt manifest
python fetch_lib.py --from-file requirements.txt --out ./libs
```

---

## Repository Structure
```text
CPP_Thesis_Library/
├── Wrap_Library/          # C++20 API wrapper + library.properties + requirements.txt
├── Math_Library/          # C++11 NanoMath headers (src/), examples/, library.properties, requirements.txt
├── fetch_lib.py           # Selective & MCU-adaptive Python 3 puller
├── requirements.txt       # Example selective manifest
└── README.md
```
