#include "netdiagx/protocol_header.hpp"
#include "netdiagx/order_packet.hpp"
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <cstring>

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port   = htons(9100);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("connect"); return 1;
    }

    ProtocolHeader hdr{1, uint16_t(sizeof(ProtocolHeader) + sizeof(OrderPacket)), 1};
    OrderPacket pkt{1, 'B', 10, 100.5f};

    uint8_t buffer[sizeof(hdr) + sizeof(pkt)];
    std::memcpy(buffer, &hdr, sizeof(hdr));
    std::memcpy(buffer + sizeof(hdr), &pkt, sizeof(pkt));

    send(sock, buffer, sizeof(buffer), 0);
    std::cout << "[Client] Sent ORDER id=1 qty=10 price=100.5\n";

    hdr = {2, uint16_t(sizeof(ProtocolHeader) + sizeof(CancelPacket)), 2};
    CancelPacket cancel{1};
    std::memcpy(buffer, &hdr, sizeof(hdr));
    std::memcpy(buffer + sizeof(hdr), &cancel, sizeof(cancel));

    send(sock, buffer, sizeof(hdr) + sizeof(cancel), 0);
    std::cout << "[Client] Sent CANCEL id=1\n";

    close(sock);
}
