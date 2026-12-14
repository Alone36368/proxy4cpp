#include "proxy4cpp/logging/logger.h"

namespace proxy4cpp::logging {

void initialize(spdlog::level::level_enum level)
{
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] [thread %t] %v");
    spdlog::set_level(level);
}
}
