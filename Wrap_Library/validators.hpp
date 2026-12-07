#pragma once
// validators.hpp - CHECKERS FOR DIFFERENT APIS
// GANTO YAN: different APIs report errors differently (0, null, negative, HTTP status, etc.)
// so each one gets its own checker. Add more here as your thesis grows!
//
// RULE : return std::nullopt if OK, return a message string if ERROR
#include <optional>
#include <string>

namespace wrap {

using Msg = std::optional<std::string>;   // nullopt = GOOD, has text = ERROR

// NO CHECKING : use this when the function only throws exceptions on error
inline constexpr auto alwaysOk = [](const auto&) -> Msg {
    return std::nullopt;
};

// C-STYLE : 0 means OK, anything else is error (common in POSIX, HAL, vendor SDKs)
inline constexpr auto zeroIsOk = [](int rc) -> Msg {
    if (rc == 0) return std::nullopt;
    return "returned code " + std::to_string(rc);
};

// POINTERS : null means error (for example fopen, malloc, etc.)
inline constexpr auto notNull = [](const auto* p) -> Msg {
    if (p) return std::nullopt;
    return "returned null";
};

// NEGATIVE = ERROR (for example read(), write(), and other POSIX calls)
inline constexpr auto nonNegative = [](long rc) -> Msg {
    if (rc >= 0) return std::nullopt;
    return "returned negative: " + std::to_string(rc);
};

// HTTP : 200-299 means OK (for example libcurl status code)
inline constexpr auto httpOk = [](long status) -> Msg {
    if (status >= 200 && status < 300) return std::nullopt;
    return "HTTP status " + std::to_string(status);
};

} // namespace wrap