add_executable(day01
	main.cpp
	MechanicalDecoySafe.cpp
)

target_link_libraries(day01 PRIVATE aoc_common)

# Due multi-config generators (Visual Studio, VS Code on Windows) Visual Studio adds Debug/, Release/ at build time
# abd CMake does not know the config (Debug, Release) at configure time so copy resources next to the executable
add_custom_command(
    TARGET day01 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/resources
            $<TARGET_FILE_DIR:day01>/resources
)
