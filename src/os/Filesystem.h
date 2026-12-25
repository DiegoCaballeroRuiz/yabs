#include <filesystem>
#include <initializer_list>
#include <string>
namespace yabs {
    std::string os_path(std::initializer_list<std::string_view> path);
    bool run_cmd(const std::string& command, const std::filesystem::path& working_dir = std::filesystem::current_path());

} // namespace yabs
