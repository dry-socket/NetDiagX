#include "netdiagx/order_packet.hpp"
#include "netdiagx/packet_analyzer.hpp"
#include <iostream>
#include <chrono>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

static inline uint64_t now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::high_resolution_clock::now().time_since_epoch()
    ).count();
}

void run_matcher_engine() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9100);
    addr.sin_addr.s_addr = INADDR_ANY;
    bind(server_fd, (sockaddr*)&addr, sizeof(addr));
    listen(server_fd, 1);

    std::cout << "[Matcher] Listening on port 9100..." << std::endl;

    int client_fd = accept(server_fd, nullptr, nullptr);

    OrderPacket pkt{};
    while (recv(client_fd, &pkt, sizeof(pkt), 0) > 0) {
        pkt.recv_ns = now_ns();

        std::cout << "[Matcher] Order " << pkt.id << " "
                  << (pkt.side == 'B' ? "BUY " : "SELL ")
                  << pkt.quantity << " @ " << pkt.price << std::endl;

        analyze_packet(pkt);
    }

    close(client_fd);
    close(server_fd);
}
