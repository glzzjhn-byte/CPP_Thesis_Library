# Wrap_Library

Header-only C++20 wrapper for API and function calls. Instead of writing manual `if` checks, try/catch blocks, and log prints around every call, `WRAP_CALL` runs the function, checks the return value with a built-in validator, logs the call/result, and returns a `wrap::Result<T>`.

## What to Call

- Include one file: `#include "wrap.hpp"`
- Wrap any call: `WRAP_CALL(validator, fn, args...)`
- Propagate errors inside functions returning `wrap::Result<T>`: `WRAP_TRY(var, expr)`
- Built-in validators (`validators.hpp`):
  - `wrap::httpOk` for HTTP status codes (200 to 299)
  - `wrap::zeroIsOk` for C/HAL functions returning `0` on success
  - `wrap::notNull` for pointers (`fopen`, `malloc`, etc.)
  - `wrap::nonNegative` for POSIX-style `>= 0` returns
  - `wrap::alwaysOk` when the function only throws exceptions on failure
- Check result: `if (res)` or `res.ok()`, then read `res.value()`, `res.valueOr(fallback)`, or `res.error()`.

## Setup

- **Arduino IDE**: Copy `Wrap_Library/` into `Arduino/libraries/Wrap_Library` (or add as a `.zip` library). `library.properties` is included. Make sure your board core uses C++20 (such as ESP32, RP2040, or STM32 with `-std=gnu++20`).
- **PlatformIO**: Put `Wrap_Library/` inside `lib/Wrap_Library` and add `-std=gnu++20` to `build_flags` in `platformio.ini`.
- **Desktop `g++` / `clang++`**:
  ```bash
  g++ -std=c++20 -Wall -Wextra main.cpp -o main
  ```
- **Using `fetch_lib.py`**:
  ```bash
  python fetch_lib.py --lib wrap --arduino --out ./Arduino/libraries/Wrap_Library
  ```
