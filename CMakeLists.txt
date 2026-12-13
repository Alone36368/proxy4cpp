cmake_minimum_required(VERSION 3.16)

project(proxy4cpp LANGUAGES CXX)

find_package(spdlog CONFIG REQUIRED)

add_executable(proxy4cpp main.cpp)
target_compile_features(proxy4cpp PRIVATE cxx_std_17)
target_link_libraries(proxy4cpp PRIVATE spdlog::spdlog)
