#include "proxy4cpp/logging/logger.h"

#include <spdlog/sinks/base_sink.h>
#include <spdlog/sinks/dist_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>

#include <iostream>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

namespace {

struct log_entry {
    spdlog::level::level_enum level;
    std::string message;
};

class capture_sink : public spdlog::sinks::base_sink<std::mutex> {
public:
    const std::vector<log_entry>& entries() const
    {
        return entries_;
    }

protected:
    void sink_it_(const spdlog::details::log_msg& message) override
    {
        entries_.push_back({
            message.level,
            std::string(message.payload.data(), message.payload.size()),
        });
    }

    void flush_() override
    {
    }

private:
    std::vector<log_entry> entries_;
};

bool check(bool condition, const char* message)
{
    if (!condition) {
        std::cerr << "logger test failed: " << message << '\n';
        return false;
    }
    return true;
}

} // namespace

int main()
{
    auto sink = std::make_shared<capture_sink>();
    auto combined_sink = std::make_shared<spdlog::sinks::dist_sink_mt>();
    combined_sink->add_sink(std::make_shared<spdlog::sinks::stdout_color_sink_mt>());
    combined_sink->add_sink(sink);
    auto logger = std::make_shared<spdlog::logger>("logger_tests", combined_sink);
    spdlog::set_default_logger(logger);

    proxy4cpp::logging::initialize(spdlog::level::info);

    if (!check(logger->level() == spdlog::level::info, "initialize sets the log level")) {
        return 1;
    }

    proxy4cpp::logging::debug("filtered debug {}", 1);
    proxy4cpp::logging::info("client {} connected", 42);
    proxy4cpp::logging::error("server error: {}", "timeout");

    const auto& entries = sink->entries();
    if (!check(entries.size() == 2, "messages below the configured level are filtered")) {
        return 1;
    }
    if (!check(entries[0].level == spdlog::level::info, "info severity is preserved")) {
        return 1;
    }
    if (!check(entries[0].message == "client 42 connected", "info arguments are formatted")) {
        return 1;
    }
    if (!check(entries[1].level == spdlog::level::err, "error severity is preserved")) {
        return 1;
    }
    if (!check(entries[1].message == "server error: timeout", "error arguments are formatted")) {
        return 1;
    }

    return 0;
}
