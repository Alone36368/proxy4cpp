#include <spdlog/spdlog.h>

int main()
{
    spdlog::set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] [thread %t] %v");
    spdlog::set_level(spdlog::level::info);

    spdlog::info("proxy4cpp starting");
    return 0;
}