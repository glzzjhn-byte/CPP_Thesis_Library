#pragma once
// error.hpp - ERROR STRUCT
// This is what gets passed around when something goes wrong
#include <source_location>
#include <string>

namespace wrap {

struct Error {
    std::string api;               // Which API/function failed (for example "readSensor")
    std::string message;           // Why it failed (for example "returned code -5")
    std::source_location where;    // Where YOU called it from, not inside the library
};

} // namespace wrap