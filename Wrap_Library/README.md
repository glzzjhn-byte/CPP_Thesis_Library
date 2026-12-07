# Wrap_Library

Lightweight, header-only **C++20** API call wrapper providing `wrap::Result<T>`, built-in return-value validators (`zeroIsOk`, `notNull`, `nonNegative`, `httpOk`, `alwaysOk`), exception catching, and automatic `std::source_location` logging.

## Quick Start

### 1. Instant Arduino IDE / PlatformIO Drop-In
- **Arduino IDE**: Copy `Wrap_Library/` into your `Arduino/libraries/` folder (or compress it as a `.zip` and use **Sketch -> Include Library -> Add .ZIP Library...**). `library.properties` is already included.
  - Note: Requires a C++20-capable board core (such as ESP32, RP2040, or STM32 cores configured for `-std=gnu++20`).
- **PlatformIO**: Copy `Wrap_Library/` into `lib/Wrap_Library` and add `-std=gnu++20` to `build_flags` in `platformio.ini`.

### 2. Desktop `g++` / `clang++`
```bash
g++ -std=c++20 -Wall -Wextra main.cpp -o main
```

### 3. Pull Directly via `fetch_lib.py`
From the root repository or using `requirements.txt`:
```bash
python fetch_lib.py --lib wrap --arduino --out ./Wrap_Library
# or:
python fetch_lib.py --from-file Wrap_Library/requirements.txt --out ./Wrap_Library
```

## Included Headers
- `wrap.hpp` — single entry point (`#include "wrap.hpp"`)
- `call.hpp` — `wrap::call`, `WRAP_CALL(...)`, `WRAP_TRY(...)`
- `result.hpp` — `wrap::Result<T>` and `wrap::Unit`
- `error.hpp` — `wrap::Error` with `std::source_location`
- `validators.hpp` — `alwaysOk`, `zeroIsOk`, `notNull`, `nonNegative`, `httpOk`
- `log.hpp` — `logCall`, `logReturn`, `logError` (customizable for UART/Serial/file)
