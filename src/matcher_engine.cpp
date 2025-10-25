#include "netdiagx/matcher_engine.hpp"
#include "netdiagx/order_packet.hpp"
#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include "netdiagx/packet_analyzer.hpp"


void run_matcher_engine() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); return; }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(9100);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); close(sock); return; }
    listen(sock, 5);
    std::cout << "[Matcher] Listening on port 9100...\n";

    int client = accept(sock, nullptr, nullptr);
    if (client < 0) { perror("accept"); close(sock); return; }

    OrderPacket pkt{};
    while (true) {
        ssize_t n = recv(client, &pkt, sizeof(pkt), 0);
        if (n <= 0) break;

        std::cout << "[Matcher] Order " << pkt.id << " "
                  << (pkt.side == 'B' ? "BUY" : "SELL")
                  << " " << pkt.quantity << " @ " << pkt.price << "\n";

        analyze_packet(pkt);
    }
    close(client);
    close(sock);
}
