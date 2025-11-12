cmake_minimum_required(VERSION 3.30)
project(zenithcache LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
Set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

include(FetchContent)

FetchContent_Declare(asio URL https://github.com/chriskohlhoff/asio/archive/refs/tags/asio-1-30-2.tar.gz)

FetchContent_Declare(fmt URL https://github.com/fmtlib/fmt/archive/refs/tags/11.0.2.tar.gz)

FetchContent_Declare(spdlog URL https://github.com/gabime/spdlog/archive/refs/tags/v1.13.0.tar.gz)

FetchContent_Declare(yamlcpp URL https://github.com/jbeder/yaml-cpp/archive/refs/tags/0.8.0.tar.gz)

FetchContent_Declare(googletest URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.tar.gz)

FetchContent_Declare(benchmark URL https://github.com/google/benchmark/archive/refs/tags/v1.8.4.tar.gz)
set(FMT_HEADER_ONLY ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(asio fmt spdlog yamlcpp googletest benchmark)

add_library(zenithcache_lib)
target_include_directories(zenithcache_lib PUBLIC ${CMAKE_SOURCE_DIR}/include ${asio_SOURCE_DIR}/asio/include)
find_package(Threads REQUIRED)
target_link_libraries(zenithcache_lib
        PUBLIC
        fmt::fmt
        spdlog::spdlog_header_only
        yaml-cpp
        Threads::Threads
)
target_compile_definitions(zenithcache_lib PUBLIC ASIO_STANDALONE)
target_sources(zenithcache_lib
    PRIVATE
        src/config/config.cpp
        src/core/shard.cpp
        src/core/sharded_store.cpp
        src/server/protocol.cpp
        src/server/session.cpp
)

add_executable(zenithcache src/main.cpp)
target_link_libraries(zenithcache PRIVATE zenithcache_lib)

enable_testing()
