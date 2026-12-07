# NanoMath (`Math_Library`)

Ultra-compact, **zero-heap**, **zero-STL**, **C++11** math library engineered for resource-constrained microcontrollers (8-bit AVR Arduino Uno/Nano up to 32-bit ESP32, STM32, and RP2040).

## Modules
| Module | Header | Flash Tables | RAM / Instance | Highlights |
|---|---|---|---|---|
| `fixed` | `nm_fixed.hpp` | 0 B | 0 B | Q16.16 & Q15 fixed-point (`q16_mul`, `q16_div`, `q16_add_sat`, `q16_lerp`, exact `q16_sqrt`) |
| `trig` | `nm_trig.hpp` | 158 B (`PROGMEM` on AVR) | 0 B | 65-entry quarter-wave `sin`/`cos`, 14-step CORDIC `atan2`, UB-free fast `nm_inv_sqrt`/`nm_sqrt` |
| `filters` | `nm_filters.hpp` | 0 B | 4–28 B | `PID` (28 B), `Kalman1D` (16 B), `EMAf` (8 B), `EMAShift<Shift>` (4 B) |

## Adaptive Precision
- On **AVR** (`__AVR__` or `--mcu avr`), `NM_USE_FIXED_POINT` defaults to `1`, so `nm::PID` and `nm::Kalman1D` alias to `PIDq16` and `Kalman1Dq16` (no software floating-point bloat).
- On **32-bit MCUs** (`esp32`, `stm32`, `rp2040`), `NM_USE_FIXED_POINT` defaults to `0`, so `nm::PID` and `nm::Kalman1D` alias to `PIDf` and `Kalman1Df`.

## Selective Pull (Only Download What Fits Your MCU)
Use `fetch_lib.py` from the repository root:
```bash
# Pull only trig + filters adapted for Arduino Uno (AVR) with Arduino library.properties:
python fetch_lib.py --lib math --modules trig,filters --mcu avr --arduino --out ./Arduino/libraries/NanoMath

# Or pull from a requirements.txt file:
python fetch_lib.py --from-file Math_Library/requirements.txt --out ./NanoMath
```

## Full Library Arduino IDE Install
Copy `Math_Library/` into `Arduino/libraries/NanoMath/` (or ZIP `Math_Library/` and add via **Sketch -> Include Library -> Add .ZIP Library...**), then `#include <nanomath.hpp>`.
