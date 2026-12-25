#include <filesystem>
#include <string>
namespace yabs {

#ifdef _WIN32
    const std::string OS_SEPARATOR = "\\";
#else
    const std::string OS_SEPARATOR = "/";
#endif

    bool run_cmd(const std::string& command, const std::filesystem::path& working_dir = std::filesystem::current_path());

} // namespace yabs
