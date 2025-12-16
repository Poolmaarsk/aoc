#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <exception>
#include <iostream>
#ifdef __GNUC__  // backward only for GCC/Clang/MSVC
#include <backward.hpp>
namespace backward {
    backward::SignalHandling sh;
}
#endif

    inline void handle_exception(const std::exception& e)
    {
        SPDLOG_ERROR("Exception: {}", e.what());
#ifdef __GNUC__
        backward::StackTrace st;
        st.load_here(32);
        backward::Printer p;
        p.object = true;
        p.color_mode = backward::ColorMode::always;
        p.address = true;
        p.print(st, stderr);
#endif
    }

// Set a global pattern once at program start.
// Pattern tokens used below:
//   %Y-%m-%d %H:%M:%S.%e    timestamp with milliseconds
//   [pid:%P]                process id
//   [tid:%t]                thread id
//   [%n]                    logger name
//   [%^%l%$]                colored log level (%^ .. %$ turns on/off color)
//   %s:%#                   short source filename and line number
//   %!                      function name (SPDLOG_FUNCTION)
//   - %v                    the log message
inline void init_logging()
{
    // create a default console logger (optional)
    auto console = spdlog::stdout_color_mt("console");
    spdlog::set_default_logger(console);

    // pattern: date time [pid:tid] [logger] [LEVEL] function filename:line - message
    spdlog::set_pattern("%Y-%m-%d %H:%M:%S.%e [%P:%t] [%n] [%^%l%$] %! %s:%# - %v");

    // set logging level: debug in debug builds, info otherwise
#ifndef NDEBUG
    spdlog::set_level(spdlog::level::debug);
#else
    spdlog::set_level(spdlog::level::info);
#endif
}

// Helper macros that automatically pass source location.
// SPDLOG_FUNCTION expands to a pretty function name (includes class on member functions).
// Usage: LOG_INFO("Hello {}" , arg);
#define LOG_WITH_LEVEL(level, ...) \
    (spdlog::default_logger()->log(spdlog::source_loc{__FILE__, __LINE__, SPDLOG_FUNCTION}, level, __VA_ARGS__))

#define LOG_DEBUG(...) LOG_WITH_LEVEL(spdlog::level::debug, __VA_ARGS__)	
#define LOG_INFO(...)  LOG_WITH_LEVEL(spdlog::level::info,  __VA_ARGS__)
#define LOG_WARN(...)  LOG_WITH_LEVEL(spdlog::level::warn,  __VA_ARGS__)
#define LOG_ERROR(...) LOG_WITH_LEVEL(spdlog::level::err,   __VA_ARGS__)
#define LOG_CRITICAL(...) LOG_WITH_LEVEL(spdlog::level::critical, __VA_ARGS__)

#endif // LOGGER_HPP