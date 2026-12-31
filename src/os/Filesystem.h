#pragma once 

#include <cstddef>
#include <filesystem>
#include <initializer_list>
#include <optional>
#include <fstream>
#include <string>

namespace yabs {

#ifdef _WIN32
    constexpr const char* NULL_DEVICE = "NUL";
#else
    constexpr const char* NULL_DEVICE = "/dev/null";
#endif
const std::string FULL_SILENCE = std::string(" >") + NULL_DEVICE + " 2>&1";
const std::string ONLY_STDERR =  std::string(" >") + NULL_DEVICE;
const std::string NO_SILENCE = "";


std::filesystem::path os_path(std::initializer_list<std::filesystem::path> path);
bool run_cmd(
    const std::string &command,
    const std::filesystem::path &working_dir = std::filesystem::current_path(),
    const std::string &silence_level = FULL_SILENCE
);

std::optional<std::ofstream> create_file(const std::filesystem::path& path);
bool create_file_with_content(const std::filesystem::path& path, const unsigned char* data, std::size_t data_len);

} // namespace yabs
