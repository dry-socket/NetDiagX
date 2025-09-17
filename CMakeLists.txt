cmake_minimum_required(VERSION 3.15)
project(NetDiagX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Main binary
add_executable(netdiagx
    src/main.cpp
    src/echo_server.cpp
    src/packet_analyzer.cpp
    src/matcher_engine.cpp
)

target_include_directories(netdiagx PRIVATE include)

# Unit tests (using GoogleTest)
enable_testing()
add_subdirectory(tests)
