#include "matcher_engine.hpp"
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>
#include <cstring>

#pragma pack(push, 1)
struct OrderMsg {
    char side;      // 'B' or 'S'
    uint32_t id;
    double price;
    uint32_t qty;
};
#pragma pack(pop)

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9100);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    connect(sock, (sockaddr*)&addr, sizeof(addr));

    OrderMsg order{'B', 1, 100.5, 10};
    send(sock, &order, sizeof(order), 0);

    std::cout << "[Client] Sent BUY id=1 @100.5 x10\n";
    close(sock);
}
