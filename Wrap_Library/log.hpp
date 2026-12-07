#pragma once
// log.hpp - ALL LOGS GO HERE
// Want to print to a file or UART instead? CHANGE IT HERE
#include <iostream>
#include <string_view>
#include "error.hpp"

namespace wrap {

inline void logCall(std::string_view api) {
    std::cerr << "[API_CALL]   " << api << "\n";
}

inline void logReturn(std::string_view api) {
    std::cerr << "[API_RETURN] " << api << " ok\n";
}

inline void logError(const Error& e) {
    std::cerr << "[API_ERROR]  " << e.api << ": " << e.message
              << " (" << e.where.file_name() << ":" << e.where.line() << ")\n";
}

} // namespace wrap