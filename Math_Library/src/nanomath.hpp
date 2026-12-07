#pragma once
// nanomath.hpp - Umbrella Header for NanoMath
// Automatically includes whichever modules are present in this folder.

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
