cmake_minimum_required(VERSION 3.13)
project(yabs LANGUAGES C CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# ---------------------------------------------------------------------------
# C++11
# ---------------------------------------------------------------------------
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ---------------------------------------------------------------------------
# Output everything (executable + static libs) into target/
# ---------------------------------------------------------------------------
set(OUTPUT_DIR ${CMAKE_SOURCE_DIR}/target)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIR})
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${OUTPUT_DIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${OUTPUT_DIR})

# Multi-config generators (Visual Studio, Xcode) append a per-config subdir;
# force them into target/ as well.
foreach(CONFIG_TYPE ${CMAKE_CONFIGURATION_TYPES})
    string(TOUPPER ${CONFIG_TYPE} CONFIG_UPPER)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${OUTPUT_DIR})
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${OUTPUT_DIR})
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY_${CONFIG_UPPER} ${OUTPUT_DIR})
endforeach()

# ---------------------------------------------------------------------------
# Lua: vendored static library
# ---------------------------------------------------------------------------
set(LUA_DIR ${CMAKE_SOURCE_DIR}/vendor/lua-5.5.1/)
set(LUA_SRC_DIR ${LUA_DIR}/src)

file(GLOB LUA_SOURCES CONFIGURE_DEPENDS ${LUA_SRC_DIR}/*.c)

# lua.c (interpreter) and luac.c (compiler) each define main(); exclude them.
list(FILTER LUA_SOURCES EXCLUDE REGEX ".*/(lua|luac)\\.c$")

add_library(lua STATIC ${LUA_SOURCES})

# PUBLIC => anything linking against `lua` also gets this include dir.
target_include_directories(lua PUBLIC ${LUA_SRC_DIR})

if(UNIX)
    target_link_libraries(lua PUBLIC m)  # Lua needs libm
endif()

# ---------------------------------------------------------------------------
# Project sources: every .cpp under src/ (recursively)
# ---------------------------------------------------------------------------
file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*.cpp
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# ---------------------------------------------------------------------------
# Include dirs: src/ and every subdirectory inside it, recursively
# ---------------------------------------------------------------------------
file(GLOB_RECURSE SRC_ENTRIES LIST_DIRECTORIES true CONFIGURE_DEPENDS
    ${CMAKE_SOURCE_DIR}/src/*
)

set(PROJECT_INCLUDE_DIRS ${CMAKE_SOURCE_DIR}/src)
foreach(ENTRY ${SRC_ENTRIES})
    if(IS_DIRECTORY ${ENTRY})
        list(APPEND PROJECT_INCLUDE_DIRS ${ENTRY})
    endif()
endforeach()

target_include_directories(${PROJECT_NAME} PRIVATE ${PROJECT_INCLUDE_DIRS})

# ---------------------------------------------------------------------------
# Link: Lua (static) + fully static executable
# ---------------------------------------------------------------------------
target_link_libraries(${PROJECT_NAME} PRIVATE lua)

if(MSVC)
    # Static CRT
    set_property(TARGET ${PROJECT_NAME} lua PROPERTY
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
elseif(NOT APPLE)
    # Fully static binary (not supported on macOS)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()
