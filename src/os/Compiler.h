#include <initializer_list>
#include <optional>
#include <string>

namespace yabs {
namespace compiler {

#if defined(_WIN32)
    constexpr auto CC_CANDIDATES   = {"cl", "clang",   "gcc"};
    constexpr auto CPPC_CANDIDATES = {"cl", "clang++", "g++"};
#else
    constexpr auto CC_CANDIDATES   = {"cc",  "clang",   "gcc"};
    constexpr auto CPPC_CANDIDATES = {"c++", "clang++", "g++"};
#endif

bool windows_style(const std::string& compiler);
bool works(const std::string& compiler);
std::optional<std::string> find_compiler(bool cpp = false);

} // namespace compiler
} // namespace yabs
