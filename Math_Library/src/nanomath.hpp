#pragma once
// nanomath.hpp - INCLUDE THIS ONE FILE
// Kung anong modules lang yung pinull mo via fetch_lib.py, yun lang i-iinclude nito.
// Walang missing-file drama, GOOD TO GO agad!

#include "nm_config.hpp"

#if defined(__has_include)
    #if __has_include("nm_fixed.hpp")
        #include "nm_fixed.hpp"
    #endif
    #if __has_include("nm_trig.hpp")
        #include "nm_trig.hpp"
    #endif
    #if __has_include("nm_filters.hpp")
        #include "nm_filters.hpp"
    #endif
#else
    #include "nm_fixed.hpp"
    #include "nm_trig.hpp"
    #include "nm_filters.hpp"
#endif
