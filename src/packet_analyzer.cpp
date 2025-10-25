#include "netdiagx/packet_analyzer.hpp"
#include <iostream>

void analyze_packet(const OrderPacket &pkt) {
    using namespace std::chrono;
    double delta_t = duration_cast<duration<double, std::milli>>(pkt.recv_time - pkt.send_time).count();

    std::cout << "[Analyzer] Δt=" << delta_t << " ms  "
              << "ID=" << pkt.id << " "
              << (pkt.side == 'B' ? "BUY " : "SELL ")
              << pkt.quantity << "@" << pkt.price << std::endl;
}

void run_packet_analyzer(const char *filename) {
    std::cout << "[Analyzer] Running with file: " << filename << std::endl;
}
