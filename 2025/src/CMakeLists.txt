add_library(aoc_common INTERFACE)
# Include the common directory for all targets for IDE support
target_include_directories(aoc_common
	INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(aoc_common
	INTERFACE spdlog::spdlog
)

if(MSVC)
    target_compile_options(aoc_common INTERFACE /W4 /WX)
else()
    target_compile_options(aoc_common INTERFACE
        -Wall
        -Wextra
        -Wpedantic
        -Werror
        -Wconversion
        -Wsign-conversion
        -Wshadow
        -Wold-style-cast
        -Wunused
        -Wdouble-promotion
    )
endif()

add_subdirectory("Day 01 Secret Entrance")
add_subdirectory("Day 02 Gift Shop")
