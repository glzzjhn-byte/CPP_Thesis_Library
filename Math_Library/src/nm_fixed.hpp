#pragma once
// nm_fixed.hpp - Compact Fixed-Point Arithmetic (Q16.16 & Q15)
// Designed for no-FPU microcontrollers (AVR, Cortex-M0, etc.).

#include "nm_config.hpp"
#include <stdint.h>

namespace nm {

using q16_t = int32_t;
using q15_t = int16_t;

static const int32_t Q16_SHIFT  = 16;
static const q16_t   Q16_ONE    = 65536;
static const q16_t   Q16_HALF   = 32768;
static const q16_t   Q16_PI     = 205887; // round(3.14159265 * 65536)
static const q16_t   Q16_TWO_PI = 411775; // round(6.28318530 * 65536)

NM_INLINE q16_t q16_from_int(int32_t x) {
    return (q16_t)((uint32_t)x << Q16_SHIFT);
}

NM_INLINE q16_t q16_from_float(float x) {
    return (q16_t)(x >= 0.0f ? (x * 65536.0f + 0.5f) : (x * 65536.0f - 0.5f));
}

NM_INLINE int32_t q16_to_int(q16_t x) {
    return (int32_t)(x / Q16_ONE);
}

NM_INLINE float q16_to_float(q16_t x) {
    return (float)x * (1.0f / 65536.0f);
}

NM_INLINE q15_t q15_from_float(float x) {
    if (x >= 1.0f) return 32767;
    if (x <= -1.0f) return -32768;
    return (q15_t)(x >= 0.0f ? (x * 32767.0f + 0.5f) : (x * 32767.0f - 0.5f));
}

NM_INLINE float q15_to_float(q15_t x) {
    return (float)x * (1.0f / 32767.0f);
}

NM_INLINE q16_t q16_add_sat(q16_t a, q16_t b) {
    int64_t s = (int64_t)a + (int64_t)b;
    if (s > INT32_MAX) return INT32_MAX;
    if (s < INT32_MIN) return INT32_MIN;
    return (q16_t)s;
}

NM_INLINE q16_t q16_sub_sat(q16_t a, q16_t b) {
    int64_t d = (int64_t)a - (int64_t)b;
    if (d > INT32_MAX) return INT32_MAX;
    if (d < INT32_MIN) return INT32_MIN;
    return (q16_t)d;
}

NM_INLINE q16_t q16_mul(q16_t a, q16_t b) {
    return (q16_t)(((int64_t)a * (int64_t)b) >> Q16_SHIFT);
}

NM_INLINE q16_t q16_div(q16_t a, q16_t b) {
    if (b == 0) {
        return a >= 0 ? INT32_MAX : INT32_MIN;
    }
    return (q16_t)(((int64_t)a * 65536LL) / (int64_t)b);
}

NM_INLINE q16_t q16_abs(q16_t x) {
    if (x == INT32_MIN) return INT32_MAX;
    return x < 0 ? -x : x;
}

NM_INLINE q16_t q16_clamp(q16_t x, q16_t lo, q16_t hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

NM_INLINE q16_t q16_lerp(q16_t a, q16_t b, q16_t t) {
    return a + q16_mul(b - a, t);
}

// Exact integer binary digit-by-digit square root of ((uint64_t)x << 16).
NM_INLINE q16_t q16_sqrt(q16_t x) {
    if (x <= 0) return 0;
    uint64_t n = (uint64_t)x << 16;
    uint64_t res = 0;
    uint64_t bit = (uint64_t)1 << 46;
    while (bit > n) {
        bit >>= 2;
    }
    while (bit != 0) {
        if (n >= res + bit) {
            n -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return (q16_t)res;
}

} // namespace nm
