cmake_minimum_required(VERSION 3.15)
project(NetDiagX LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# === Main binary ===
add_executable(netdiagx
    src/main.cpp
    src/echo_server.cpp
    src/packet_analyzer.cpp
    src/matcher_engine.cpp
    src/latency_logger.cpp
)

target_include_directories(netdiagx PRIVATE include)

# === Send Order Tool ===
add_executable(send_order
    src/send_order.cpp
    src/matcher_engine.cpp
    src/packet_analyzer.cpp   # <-- add this line
    src/latency_logger.cpp  # <-- add this line
)

target_include_directories(send_order PRIVATE include)

# === Unit Tests ===
enable_testing()
add_subdirectory(tests)
