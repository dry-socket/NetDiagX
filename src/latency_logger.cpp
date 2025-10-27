#include "netdiagx/latency_logger.hpp"
#include <iomanip>

LatencyLogger::LatencyLogger(const std::string &filename) {
    file_.open(filename, std::ios::out | std::ios::trunc);
    file_ << "timestamp_ms,latency_ms\n";
}

void LatencyLogger::log(double latency_ms) {
    using namespace std::chrono;
    auto now = duration_cast<milliseconds>(
        steady_clock::now().time_since_epoch()).count();

    std::lock_guard<std::mutex> lock(mtx_);
    file_ << now << "," << std::fixed << std::setprecision(6) << latency_ms << "\n";
}

LatencyLogger::~LatencyLogger() {
    file_.close();
}
