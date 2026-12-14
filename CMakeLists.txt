cmake_minimum_required(VERSION 3.16)

project(proxy4cpp LANGUAGES CXX)

find_package(spdlog CONFIG REQUIRED)
include(CTest)

add_executable(proxy4cpp
    main.cpp
    src/common/error.cpp
    src/config/config.cpp
    src/core/client_session.cpp
    src/core/proxy_server.cpp
    src/http/http_parser.cpp
    src/http/http_request.cpp
    src/http/http_response.cpp
    src/logging/logger.cpp
    src/net/tcp_connection.cpp
    src/net/tcp_listener.cpp
    src/proxy/proxy_handler.cpp
    src/proxy/upstream_connector.cpp
    src/security/access_control.cpp
)
target_include_directories(proxy4cpp PRIVATE include)
target_compile_features(proxy4cpp PRIVATE cxx_std_17)
target_link_libraries(proxy4cpp PRIVATE spdlog::spdlog)

if(BUILD_TESTING)
    add_executable(logger_tests
        tests/logging/logger_test.cpp
        src/logging/logger.cpp
    )
    target_include_directories(logger_tests PRIVATE include)
    target_compile_features(logger_tests PRIVATE cxx_std_17)
    target_link_libraries(logger_tests PRIVATE spdlog::spdlog)
    add_test(NAME logger_tests COMMAND logger_tests)
endif()
