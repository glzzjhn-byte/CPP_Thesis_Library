#pragma once
// nm_trig.hpp - FAST TRIG, CORDIC ATAN2, AT FAST INV-SQRT
// GANTO YAN: mabigat yung standard <cmath> sin/cos/atan2 sa Flash ng MCU (ilang KB agad!).
// Dito 158 bytes lang LAHAT ng tables (130 B sine LUT + 28 B CORDIC). Sobrang tipid!

#include "nm_config.hpp"
#include <stdint.h>
#include <string.h>

namespace nm {

namespace detail {

// QUARTER-WAVE SINE LUT : 0 to 90 deg lang nilagay natin (130 bytes)
// Yung ibang quadrants? I-mirror at i-flip na lang sa code, bakit mo pa i-store lahat diba!
static const int16_t SIN_Q15_LUT[65] NM_PROGMEM = {
        0,   804,  1608,  2410,  3212,  4011,  4808,  5602,  6393,  7179,
     7962,  8739,  9512, 10278, 11039, 11793, 12539, 13279, 14010, 14732,
    15446, 16151, 16846, 17530, 18204, 18868, 19519, 20159, 20787, 21403,
    22005, 22594, 23170, 23731, 24279, 24811, 25329, 25832, 26319, 26790,
    27245, 27683, 28105, 28510, 28898, 29268, 29621, 29956, 30273, 30571,
    30852, 31113, 31356, 31580, 31785, 31971, 32137, 32285, 32412, 32521,
    32609, 32678, 32728, 32757, 32767
};

// CORDIC ARCTAN TABLE : 14 steps lang (28 bytes), shifts & adds lang — walang division!
static const uint16_t CORDIC_ATAN_LUT[14] NM_PROGMEM = {
    8192, 4836, 2555, 1297, 651, 326, 163, 81, 41, 20, 10, 5, 3, 1
};

} // namespace detail

// SINE (BAM -> Q15) : Binary Angular Measurement! 0..65535 = 0..360 deg (automatic wrap-around!)
// Output ay Q15 (-32767 to +32767), may linear interpolation para smooth na smooth
NM_INLINE int16_t nm_sin_q15(uint16_t bam) {
    uint8_t q = (uint8_t)(bam >> 14);            // Aling quadrant? (0, 1, 2, or 3)
    uint16_t pos = (uint16_t)(bam & 0x3FFFu);    // Position inside quadrant
    int32_t val;

    if (q & 1u) {
        // Odd quadrant (Q1 or Q3): mirror pabalik para sakto sa quarter-wave LUT
        uint16_t m = (uint16_t)(16384u - pos);
        uint8_t idx = (uint8_t)(m >> 8);
        if (idx >= 64u) {
            val = nm_read_i16(&detail::SIN_Q15_LUT[64]);
        } else {
            uint8_t frac = (uint8_t)(m & 0xFFu);
            int32_t y0 = nm_read_i16(&detail::SIN_Q15_LUT[idx]);
            int32_t y1 = nm_read_i16(&detail::SIN_Q15_LUT[idx + 1u]);
            val = y0 + (((y1 - y0) * (int32_t)frac) >> 8);
        }
    } else {
        uint8_t idx = (uint8_t)(pos >> 8);
        uint8_t frac = (uint8_t)(pos & 0xFFu);
        int32_t y0 = nm_read_i16(&detail::SIN_Q15_LUT[idx]);
        int32_t y1 = nm_read_i16(&detail::SIN_Q15_LUT[idx + 1u]);
        val = y0 + (((y1 - y0) * (int32_t)frac) >> 8);
    }

    return (q >= 2u) ? (int16_t)(-val) : (int16_t)val;  // Q2 & Q3 ay negative
}

// COSINE : sine lang din naman yan na +90 degrees (+16384 in BAM). Work smarter!
NM_INLINE int16_t nm_cos_q15(uint16_t bam) {
    return nm_sin_q15((uint16_t)(bam + 16384u));
}

// CORDIC ATAN2 : ibibigay yung angle (0..65535 BAM) gamit pure bit-shifts at add/sub lang
NM_INLINE uint16_t nm_atan2_bam(int32_t y, int32_t x) {
    if (x == 0 && y == 0) return 0u;
    if (x == 0) return (y > 0) ? 16384u : 49152u;
    if (y == 0) return (x >= 0) ? 0u : 32768u;

    // Pinaliit muna pag sobrang laki para di mag-overflow sa CORDIC gain (~1.647x)
    const int32_t lim = (int32_t)1 << 28;
    while (x > lim || x < -lim || y > lim || y < -lim) {
        x /= 2;
        y /= 2;
    }

    // Kung nasa left half-plane (x < 0), ikot muna ng 180 deg (+32768 BAM)
    uint16_t angle = 0u;
    if (x < 0) {
        x = -x;
        y = -y;
        angle = 32768u;
    }

    // Vectoring loop: habang di pa 0 yung y, rotate lang nang rotate hanggang tumama
    for (uint8_t k = 0; k < 14u; ++k) {
        int32_t x_shift = x >> k;
        int32_t y_shift = (y >= 0) ? (y >> k) : -((-y) >> k);
        uint16_t step = nm_read_u16(&detail::CORDIC_ATAN_LUT[k]);
        if (y > 0) {
            int32_t nx = x + y_shift;
            int32_t ny = y - x_shift;
            angle = (uint16_t)(angle + step);
            x = nx;
            y = ny;
        } else if (y < 0) {
            int32_t nx = x - y_shift;
            int32_t ny = y + x_shift;
            angle = (uint16_t)(angle - step);
            x = nx;
            y = ny;
        } else {
            break;   // Saktong-sakto na, uwi na tayo
        }
    }

    return angle;
}

// FAST INV-SQRT : legendary Quake III magic number (0x5f375a86), pero UB-free gamit memcpy!
// May 2 Newton-Raphson steps para sobrang accurate pa rin kahit mabilis
NM_INLINE float nm_inv_sqrt(float x) {
    if (x <= 0.0f) return 0.0f;
    uint32_t i = 0;
    memcpy(&i, &x, sizeof(i));
    i = 0x5f375a86u - (i >> 1);   // What the...? Basta gumagana to, trust the math
    float y = 0.0f;
    memcpy(&y, &i, sizeof(y));
    float halfx = 0.5f * x;
    y = y * (1.5f - halfx * y * y);
    y = y * (1.5f - halfx * y * y);
    return y;
}

// FAST SQRT : x * (1 / sqrt(x)) = sqrt(x). Simple!
NM_INLINE float nm_sqrt(float x) {
    return (x <= 0.0f) ? 0.0f : (x * nm_inv_sqrt(x));
}

// FLOAT WRAPPERS : para sa sanay sa radians, pero LUT & CORDIC pa rin sa ilalim (no libm bloat!)
NM_INLINE float nm_sin(float rad) {
    float turns = rad * (1.0f / 6.28318530717958647692f);
    int32_t iturns = (int32_t)turns;
    turns -= (float)iturns;
    if (turns < 0.0f) turns += 1.0f;
    uint16_t bam = (uint16_t)(turns * 65536.0f + 0.5f);
    return (float)nm_sin_q15(bam) * (1.0f / 32767.0f);
}

NM_INLINE float nm_cos(float rad) {
    float turns = rad * (1.0f / 6.28318530717958647692f);
    int32_t iturns = (int32_t)turns;
    turns -= (float)iturns;
    if (turns < 0.0f) turns += 1.0f;
    uint16_t bam = (uint16_t)(turns * 65536.0f + 0.5f);
    return (float)nm_cos_q15(bam) * (1.0f / 32767.0f);
}

NM_INLINE float nm_atan2(float y, float x) {
    float ax = nm_fabs(x);
    float ay = nm_fabs(y);
    float m = ax > ay ? ax : ay;
    if (m == 0.0f) return 0.0f;
    float scale = 16777216.0f / m;   // I-normalize para di mawalan ng precision kahit maliit/malaki input
    uint16_t bam = nm_atan2_bam((int32_t)(y * scale), (int32_t)(x * scale));
    if (bam == 32768u && y >= 0.0f) {
        return 3.14159265358979323846f;
    }
    return (float)(int16_t)bam * (3.14159265358979323846f / 32768.0f);
}

} // namespace nm
