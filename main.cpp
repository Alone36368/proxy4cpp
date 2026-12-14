#include "proxy4cpp/logging/logger.h"

int main()
{
    proxy4cpp::logging::initialize();

    proxy4cpp::logging::info("proxy4cpp starting");
    return 0;
}