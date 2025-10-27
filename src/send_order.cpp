#include "netdiagx/order_packet.hpp"
#include <iostream>
#include <chrono>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>

static inline uint64_t now_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::high_resolution_clock::now().time_since_epoch()
    ).count();
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9100);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    // ---- Send an ORDER ----
    OrderPacket pkt{};
    pkt.id = 1;
    pkt.side = 'B';
    pkt.quantity = 10;
    pkt.price = 100.5;
    pkt.send_ns = now_ns();
    pkt.recv_ns = 0;

    send(sock, &pkt, sizeof(pkt), 0);
    std::cout << "[Client] Sent ORDER id=" << pkt.id 
              << " qty=" << pkt.quantity 
              << " price=" << pkt.price << std::endl;

    // ---- Send a CANCEL ---- (optional)
    pkt.side = 'S';
    pkt.quantity = 0;
    pkt.price = 0;
    pkt.id = 1;
    pkt.send_ns = now_ns();

    send(sock, &pkt, sizeof(pkt), 0);
    std::cout << "[Client] Sent CANCEL id=" << pkt.id << std::endl;

    close(sock);
    return 0;
}
