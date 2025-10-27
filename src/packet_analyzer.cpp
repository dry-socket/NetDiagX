#include "netdiagx/packet_analyzer.hpp"
#include "netdiagx/latency_logger.hpp"
#include <iostream>
#include <chrono>

static LatencyLogger g_logger("latency_log.csv");

void analyze_packet(const OrderPacket &pkt) {
    static auto last = std::chrono::steady_clock::now();
    auto now = std::chrono::steady_clock::now();

    double dt_ms = std::chrono::duration<double, std::milli>(now - last).count();
    last = now;

    g_logger.log(dt_ms);

    std::cout << "[Analyzer] Δt=" << dt_ms << " ms  "
              << "ID=" << pkt.id << " "
              << (pkt.side == 'B' ? "BUY " : "SELL ")
              << pkt.quantity << "@" << pkt.price << std::endl;
}

void run_packet_analyzer(const char *filename) {
    std::cout << "[Analyzer] Running with file: " << filename << std::endl;
}
