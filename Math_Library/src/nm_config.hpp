#pragma once
// nm_config.hpp - MCU & PRECISION SETTINGS
// GANTO YAN: iba-iba ang microcontrollers, yung iba walang FPU (like Arduino Uno)
// kaya dito natin pinipili kung fixed-point ba o float32. Zero STL, zero heap, pure C++11!

#include <stdint.h>

// USER OVERRIDE : kung gumamit ka ng fetch_lib.py --mcu <board>, automatic na to mababasa
#if defined(__has_include)
    #if __has_include("nm_user_config.hpp")
        #include "nm_user_config.hpp"
    #endif
#endif

// AUTO-DETECT : walang manual setup? bahala na compiler mag-detect!
// 1 = Q16.16 fixed-point (para sa 8-bit AVR / no-FPU MCUs para di umiyak yung Flash)
// 0 = 32-bit float (para sa ESP32 / STM32 / RP2040 / Desktop na may lakas)
#ifndef NM_USE_FIXED_POINT
    #if defined(__AVR__)
        #define NM_USE_FIXED_POINT 1
    #else
        #define NM_USE_FIXED_POINT 0
    #endif
#endif

// FLASH STORAGE : sa AVR, sobrang liit ng SRAM (2KB lang minsan!)
// kaya nilalagay natin yung lookup tables sa PROGMEM para di maubos RAM mo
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

// MINI HELPERS : para di na tayo mag-include ng mabigat na <cmath>
NM_INLINE float nm_fabs(float x) {
    return x < 0.0f ? -x : x;
}

NM_INLINE float nm_fclamp(float x, float lo, float hi) {
    return x < lo ? lo : (x > hi ? hi : x);
}

} // namespace nm
