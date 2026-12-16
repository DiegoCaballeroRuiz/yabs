#pragma once

#include <string>

namespace yabs {

// Error hanlding class for the `yabs` cli app
template <typename T> 
struct Fallible {
    // Wether the value succeeded to be provided
    bool ok;

    // The value, only valid if `ok` is true
    T value;

    Fallible<T>() = default;

    // Returns the instance's value field if instance is ok, returns `otherwise` otherwise
    T ok_or(T otherwise) {
        if(ok) return value;
        else return otherwise;
    };
};

// Read the last reason why a Fallible was constructed via the fail() method
inline std::string& failure_reason() {
    static thread_local std::string reason;
    return reason;
}

// Succeed to construct a return value by moving it into the fallible (will probably change to copy if needed later)
template<typename T>
Fallible<T> ok(T&& value) {
    Fallible<T> result;
    result.ok = true;
    result.value = value;

    return result;
}

// Fail to construct a value and optionally provide a reason as to why it failed
template<typename T>
Fallible<T> fail(std::string reason = "Failure reason not specified") {
    failure_reason() = reason;

    Fallible<T> result;
    result.ok = false;

    return result;
}

} // namespace yabs
