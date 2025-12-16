cmake_minimum_required(VERSION 3.16)
project(aoc2025
	HOMEPAGE_URL https://github.com/Poolmaarsk/aoc
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Enable generation of compile_commands.json for better IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# # Global compiler warnings
# if(MSVC)
#     # Visual Studio
#     add_compile_options(/W4 /WX)
# else()
#     # GCC / Clang
#     add_compile_options(
#         -Wall
#         -Wextra
#         -Wpedantic
#         -Werror
#         -Wconversion
#         -Wsign-conversion
#         -Wshadow
#         -Wold-style-cast
#         -Wunused
#         -Wdouble-promotion
#     )
# endif()


include(FetchContent)

# git config --global --add safe.directory PATH
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.14.1
)
FetchContent_MakeAvailable(spdlog)

FetchContent_Declare(
    backward
    GIT_REPOSITORY https://github.com/bombela/backward-cpp.git
    GIT_TAG master
)
FetchContent_MakeAvailable(backward)

add_subdirectory(src)

add_executable(aoc2025 main.cpp)