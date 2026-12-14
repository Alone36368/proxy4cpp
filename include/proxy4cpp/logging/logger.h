#pragma once

#include <spdlog/spdlog.h>

#include <utility>

namespace proxy4cpp::logging {

void initialize(spdlog::level::level_enum level = spdlog::level::info);

template <typename... Args>
void trace(spdlog::format_string_t<Args...> format, Args&&... args)
{
    spdlog::trace(format, std::forward<Args>(args)...);
}

template <typename... Args>
void debug(spdlog::format_string_t<Args...> format, Args&&... args)
{
    spdlog::debug(format, std::forward<Args>(args)...);
}

template <typename... Args>
void info(spdlog::format_string_t<Args...> format, Args&&... args)
{
    spdlog::info(format, std::forward<Args>(args)...);
}

template <typename... Args>
void warn(spdlog::format_string_t<Args...> format, Args&&... args)
{
    spdlog::warn(format, std::forward<Args>(args)...);
}

template <typename... Args>
void error(spdlog::format_string_t<Args...> format, Args&&... args)
{
    spdlog::error(format, std::forward<Args>(args)...);
}

template <typename... Args>
void critical(spdlog::format_string_t<Args...> format, Args&&... args)
{
    spdlog::critical(format, std::forward<Args>(args)...);
}
}
