#pragma once
// nm_fixed.hpp - FIXED-POINT ARITHMETIC (Q16.16 & Q15)
// GANTO YAN: walang FPU yung 8-bit MCU mo? No problem!
// Nag-ppretend lang tayong may decimal point gamit pure integers. Mabilis at tipid sa bytes!

#include "nm_config.hpp"
#include <stdint.h>

namespace nm {

// TYPES : Q16.16 = 16 bits whole number + 16 bits fraction | Q15 = pang [-1, 1] lang
using q16_t = int32_t;
using q15_t = int16_t;

// CONSTANTS : naka-scale na by 65536 (2^16) para ready to use agad
static const int32_t Q16_SHIFT  = 16;
static const q16_t   Q16_ONE    = 65536;   // 1.0
static const q16_t   Q16_HALF   = 32768;   // 0.5
static const q16_t   Q16_PI     = 205887;  // round(3.14159265 * 65536)
static const q16_t   Q16_TWO_PI = 411775;  // round(6.28318530 * 65536)

// CONVERSIONS : palit-palit lang between normal numbers and fixed-point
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

// SATURATING ADD/SUB : pag sobra na, clamp lang sa max/min — di mag-wwrap around na parang sira!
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

// MULTIPLY : gamit ng int64_t saglit para di mag-overflow bago i-shift pabalik
NM_INLINE q16_t q16_mul(q16_t a, q16_t b) {
    return (q16_t)(((int64_t)a * (int64_t)b) >> Q16_SHIFT);
}

// DIVIDE : may guard against divide-by-zero para di mag-crash yung board mo
NM_INLINE q16_t q16_div(q16_t a, q16_t b) {
    if (b == 0) {
        return a >= 0 ? INT32_MAX : INT32_MIN;   // NICE TRY, no crash today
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

// LERP : smooth transition from a to b (t = 0 -> a, t = Q16_ONE -> b)
NM_INLINE q16_t q16_lerp(q16_t a, q16_t b, q16_t t) {
    return a + q16_mul(b - a, t);
}

// INTEGER SQRT : binary digit-by-digit square root. Zero floats, exact hanggang 1 LSB!
// Kung negative yung input, 0 na lang ibabalik — wala tayong imaginary numbers dito boss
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
