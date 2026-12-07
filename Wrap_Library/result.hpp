#pragma once
// result.hpp - RESULT CONTAINER
// Holds EITHER a value OR an error, never both. Check muna before using!
#include <utility>
#include <variant>
#include "error.hpp"

namespace wrap {

// Placeholder for void. Result<void> is not allowed so we use Result<Unit>
struct Unit {};

template <class T>
class Result {
public:
    Result(T value)   : data_(std::move(value)) {}   // IT WORKED
    Result(Error err) : data_(std::move(err)) {}     // IT FAILED

    // TRUE if it worked. Check this first before grabbing the value!
    bool ok() const { return std::holds_alternative<T>(data_); }
    explicit operator bool() const { return ok(); }  // Lets you write: if (result)

    // Grab the value (make sure ok() is true first!)
    T& value() { return std::get<T>(data_); }

    // Grab the error (will crash if you call this when it actually succeeded)
    const Error& error() const { return std::get<Error>(data_); }

    // Give a backup value if it failed
    T valueOr(T fallback) const { return ok() ? std::get<T>(data_) : fallback; }

private:
    std::variant<T, Error> data_;   // Only one of these two lives here at a time
};

} // namespace wrap