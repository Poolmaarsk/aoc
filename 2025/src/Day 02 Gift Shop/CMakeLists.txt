add_executable(day02
	../common/Logger.hpp
	main.cpp
)

target_link_libraries(day02 PRIVATE aoc_common backward)
if(UNIX AND NOT APPLE)
    target_link_libraries(day02 PRIVATE execinfo)
endif()

# Due multi-config generators (Visual Studio, VS Code on Windows) Visual Studio adds Debug/, Release/ at build time
# abd CMake does not know the config (Debug, Release) at configure time so copy resources next to the executable
add_custom_command(
    TARGET day02 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/resources
            $<TARGET_FILE_DIR:day02>/resources
)
