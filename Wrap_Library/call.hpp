#pragma once
// call.hpp - CORE NG LIBRARY
// For people listening GANTO YAN: log CALL -> run the function -> check result -> log RETURN or ERROR
#include <exception>
#include <functional>
#include <source_location>
#include <string>
#include <string_view>
#include <type_traits>
#include "error.hpp"
#include "log.hpp"
#include "result.hpp"
#include "validators.hpp"

namespace wrap {

namespace detail {

// HELPER : makes an Error and logs it right away para di paulit-ulit sa baba
inline Error makeError(std::string_view api, std::string msg,
                       const std::source_location& loc) {
    Error e{std::string(api), std::move(msg), loc};
    logError(e);
    return e;
}

} // namespace detail


// MAIN WRAPPER : Actual logic
// Dito mo tatawagin yung function, check yung result, then log if OK or ERROR
// loc   = where you called it (macro grabs this automatically)
// api   = name of the function for the logs
// check = validator from validators.hpp
// fn    = the actual function to run
// args  = inputs na ipapasa sa function
template <class Check, class Fn, class... Args>
auto call(const std::source_location& loc, std::string_view api,
          Check&& check, Fn&& fn, Args&&... args)
{
    // R is the return type of fn. If void, we use Unit kasi walang value na babalik
    using R = std::invoke_result_t<Fn, Args...>;
    using T = std::conditional_t<std::is_void_v<R>, Unit, R>;

    logCall(api);

    // IF SOME LIBRARY THROWS (for example nlohmann::json::parse),
    // catch it as Error so the app doesnt just crash
    try {
        if constexpr (std::is_void_v<R>) {
            // Void function, nothing to check. If it finishes, GOOD TO GO
            std::invoke(std::forward<Fn>(fn), std::forward<Args>(args)...);
            logReturn(api);
            return Result<T>{Unit{}};
        } else {
            // Has a return value, ipapasa natin sa checker
            T value = std::invoke(std::forward<Fn>(fn), std::forward<Args>(args)...);

            if (auto msg = check(value)) {       // If there is a message, that means ERROR
                return Result<T>{detail::makeError(api, *msg, loc)};
            }
            logReturn(api);
            return Result<T>{std::move(value)};
        }
    }
    catch (const std::exception& ex) {
        return Result<T>{detail::makeError(api, std::string("exception: ") + ex.what(), loc)};
    }
    catch (...) {   // CATCH EVERYTHING ELSE that is not std::exception
        return Result<T>{detail::makeError(api, "unknown exception", loc)};
    }
}

} // namespace wrap


// MACROS : automatically grabs the function name (#fn) and the line where you called it
// Normal functions cant grab both of those automatically
#define WRAP_CALL(check, fn, ...) \
    ::wrap::call(std::source_location::current(), #fn, check, fn __VA_OPT__(,) __VA_ARGS__)

// USE THIS inside functions that also return Result
// If it fails, return the error right away para no more repetitive if-checks
#define WRAP_TRY(var, expr)   \
    auto var = (expr);        \
    if (!var) return var.error()