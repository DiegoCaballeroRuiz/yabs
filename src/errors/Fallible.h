#include <string>
namespace yabs {

    template <typename T> 
    struct Fallible {
        T value;
        bool ok;
        std::string reason;

        T ok_or(T other) {
            if(ok) return value;
            else return other;
        };
    };

    template<typename T>
    Fallible<T> ok(T value) {
        return Fallible<T> {
            .value = value,
                .ok = true,
                .reason = "",
        };
    }

    template<typename T>
    Fallible<T> fail() {
        return Fallible<T> {
            .ok = false,
                .reason = "",
        };
    }

    template<typename T>
    Fallible<T> fail(std::string reason) {
        return Fallible<T> {
            .ok = false,
            .reason = reason,
        };
    }

} // namespace yabs
