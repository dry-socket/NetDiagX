#pragma once
#include <fstream>
#include <string>
#include <mutex>
#include <chrono>

class LatencyLogger {
public:
    explicit LatencyLogger(const std::string &filename);
    void log(double latency_ms);
    ~LatencyLogger();

private:
    std::ofstream file_;
    std::mutex mtx_;
};
