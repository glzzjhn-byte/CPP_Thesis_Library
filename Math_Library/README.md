# Math_Library (NanoMath)

Compact, zero-heap, zero-STL C++11 math library for microcontrollers. Built so small boards like Arduino Uno (AVR) and 32-bit boards (ESP32, STM32, RP2040) only compile the math they actually use.

## Which Method to Call

### Fixed-Point Math (`nm_fixed.hpp`, module: `fixed`)
Use these on 8-bit boards without an FPU so you don't pay the Flash/speed cost of software floats:
- Convert numbers to/from Q16.16: `nm::q16_from_int(x)`, `nm::q16_from_float(x)`, `nm::q16_to_int(x)`, `nm::q16_to_float(x)`
- Convert Q15 values in `[-1, 1]`: `nm::q15_from_float(x)`, `nm::q15_to_float(x)`
- Safe add/subtract (clamps instead of overflowing): `nm::q16_add_sat(a, b)`, `nm::q16_sub_sat(a, b)`
- Multiply and divide (with divide-by-zero protection): `nm::q16_mul(a, b)`, `nm::q16_div(a, b)`
- Abs, clamp, linear interpolation: `nm::q16_abs(x)`, `nm::q16_clamp(x, lo, hi)`, `nm::q16_lerp(a, b, t)`
- Integer square root: `nm::q16_sqrt(x)`

### Fast Trig and Roots (`nm_trig.hpp`, module: `trig`)
Uses a 130-byte quarter-wave sine table and a 28-byte CORDIC table (158 bytes total in Flash / `PROGMEM` on AVR) instead of `<cmath>`:
- Sine and cosine in radians: `nm::nm_sin(rad)`, `nm::nm_cos(rad)`
- Two-argument arctangent in radians: `nm::nm_atan2(y, x)`
- Integer BAM trig (0 to 65535 = full circle, returns Q15): `nm::nm_sin_q15(bam)`, `nm::nm_cos_q15(bam)`, `nm::nm_atan2_bam(y, x)`
- Fast inverse square root and square root: `nm::nm_inv_sqrt(x)`, `nm::nm_sqrt(x)`

### Control and Sensor Filters (`nm_filters.hpp`, module: `filters`)
- PID controller with anti-windup (28 bytes RAM): declare `nm::PID`, call `init(kp, ki, kd, min_out, max_out)`, then `update(setpoint, measured, dt)` (or `reset()`)
- 1D Kalman filter for noisy sensor readings (16 bytes RAM): declare `nm::Kalman1D`, call `init(q, r, initial_x)`, then `update(measurement)`
- Exponential moving average (float, 8 bytes RAM): declare `nm::EMAf`, call `init(alpha, initial)`, then `update(x)`
- Integer bit-shift low-pass filter (4 bytes RAM, no float/division): declare `nm::EMAShift<Shift>`, call `init(initial)`, then `update(x)`

## Adaptive Precision by MCU

`nm::PID` and `nm::Kalman1D` automatically switch based on your board:
- On **AVR** (`__AVR__` or `--mcu avr`), `NM_USE_FIXED_POINT` is `1`, so they map to `PIDq16` and `Kalman1Dq16`.
- On **ESP32 / STM32 / RP2040 / Desktop** (`--mcu esp32`, `stm32`, `rp2040`, `32bit`), `NM_USE_FIXED_POINT` is `0`, so they map to `PIDf` and `Kalman1Df`.

## Setup

Copy the `Math_Library/` folder directly into `Arduino/libraries/NanoMath` and `#include <nanomath.hpp>`, or pull only the modules you need with `fetch_lib.py`:

```bash
# Pull only trig + filters for Arduino Uno / AVR
python fetch_lib.py --lib math --modules trig,filters --mcu avr --arduino --out ./Arduino/libraries/NanoMath

# Pull using Math_Library/requirements.txt
python fetch_lib.py --from-file Math_Library/requirements.txt --out ./NanoMath
```
