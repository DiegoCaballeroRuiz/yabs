#pragma once

#include <iostream>
#include <ostream>
#include <utility>

namespace yabs {

template <class... Ts>
void print_error(Ts&&... args) {
    std::cerr << "\033[31mERROR:\033[0m ";
    (std::cerr << ... << std::forward<Ts>(args));
    std::cerr << '\n';
}

template <class... Ts>
void stream_error(std::ostream& stream, Ts&&... args) {
    stream << "\033[31mERROR:\033[0m ";
    (stream << ... << std::forward<Ts>(args));
    stream << '\n';
}

template <class... Ts>
void print_todo(Ts&&... args) {
    std::cerr << "\033[93mTODO:\033[0m ";
    (std::cerr << ... << std::forward<Ts>(args));
    std::cerr << '\n';
}

template <class... Ts>
void print_info(Ts&&... args) {
    std::cout << "\033[34mINFO:\033[0m ";
    (std::cout << ... << std::forward<Ts>(args));
    std::cout << '\n';
}

inline void print_param(const std::string_view name, std::string_view description) {
    constexpr std::size_t columnWidth = 15;

    const std::size_t used = name.size() + 1;
    const std::size_t padding = used < columnWidth ? columnWidth - used : 1;

    std::cout << "    "
              << "\033[38;5;208m" << name << ":\033[0m"
              << std::string(padding, ' ')
              << description << '\n';
}

} // namespace yabs 
