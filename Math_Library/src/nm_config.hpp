#pragma once
// nm_config.hpp - NanoMath MCU & Precision Configuration
// Zero STL, zero heap allocation, C++11 compatible.

#include <stdint.h>

#if defined(__has_include)
    #if __has_include("nm_user_config.hpp")
        #include "nm_user_config.hpp"
    #endif
#endif

// Auto-detect target MCU if user/fetch_lib.py did not override NM_USE_FIXED_POINT.
// 1 = Q16.16 fixed-point default (AVR / no-FPU 8-bit MCUs)
// 0 = 32-bit float default (ESP32 / STM32 / RP2040 / Desktop)
#ifndef NM_USE_FIXED_POINT
    #if defined(__AVR__)
        #define NM_USE_FIXED_POINT 1
    #else
        #define NM_USE_FIXED_POINT 0
    #endif
#endif

// Flash-resident lookup tables on AVR (saves precious SRAM)
#if defined(__AVR__)
    #include <avr/pgmspace.h>
    #define NM_PROGMEM PROGMEM
    static inline int16_t nm_read_i16(const int16_t* p) {
        return (int16_t)pgm_read_word(p);
    }
    static inline uint16_t nm_read_u16(const uint16_t* p) {
        return (uint16_t)pgm_read_word(p);
    }
#else
    #define NM_PROGMEM
    static inline int16_t nm_read_i16(const int16_t* p) {
        return *p;
    }
    static inline uint16_t nm_read_u16(const uint16_t* p) {
        return *p;
    }
#endif

#define NM_INLINE static inline

namespace nm {

NM_INLINE float nm_fabs(float x) {
    return x < 0.0f ? -x : x;
}

NM_INLINE float nm_fclamp(float x, float lo, float hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

} // namespace nm
