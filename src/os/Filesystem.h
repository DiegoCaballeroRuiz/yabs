#include <filesystem>
#include <initializer_list>
#include <string>
namespace yabs {

#ifdef _WIN32
    constexpr const char* NULL_DEVICE = "NUL";
#else
    constexpr const char* NULL_DEVICE = "/dev/null";
#endif
const std::string SILENCE = std::string(" >") + NULL_DEVICE + " 2>&1";

std::string os_path(std::initializer_list<std::string_view> path);
bool run_cmd(const std::string& command, const std::filesystem::path& working_dir = std::filesystem::current_path());

} // namespace yabs
