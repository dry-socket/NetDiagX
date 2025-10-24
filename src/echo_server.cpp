#include "netdiagx/echo_server.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>

namespace {

void run_tcp_echo() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); return; }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9000);

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); return; }
    if (listen(server_fd, 5) < 0) { perror("listen"); return; }

    std::cout << "[Echo][TCP] Listening on port 9000\n";

    while (true) {
        sockaddr_in client{};
        socklen_t len = sizeof(client);
        int client_fd = accept(server_fd, (sockaddr*)&client, &len);
        if (client_fd < 0) { perror("accept"); continue; }

        std::thread([client_fd]() {
            char buf[1024];
            while (true) {
                auto start = std::chrono::steady_clock::now();
                ssize_t n = recv(client_fd, buf, sizeof(buf), 0);
                if (n <= 0) break;
                send(client_fd, buf, n, 0);
                auto end = std::chrono::steady_clock::now();
                auto rtt = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
                std::cout << "[Echo][TCP] Round-trip " << rtt << " µs\n";
            }
            close(client_fd);
        }).detach();
    }
}

void run_udp_echo() {
    int sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd < 0) { perror("socket"); return; }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9001);

    if (bind(sock_fd, (sockaddr*)&addr, sizeof(addr)) < 0) { perror("bind"); return; }

    std::cout << "[Echo][UDP] Listening on port 9001\n";

    char buf[1024];
    sockaddr_in client{};
    socklen_t len = sizeof(client);

    while (true) {
        auto start = std::chrono::steady_clock::now();
        ssize_t n = recvfrom(sock_fd, buf, sizeof(buf), 0, (sockaddr*)&client, &len);
        if (n <= 0) continue;
        sendto(sock_fd, buf, n, 0, (sockaddr*)&client, len);
        auto end = std::chrono::steady_clock::now();
        auto rtt = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();
        std::cout << "[Echo][UDP] Round-trip " << rtt << " µs\n";
    }
}

} // namespace

void run_echo_server() {
    std::thread tcp(run_tcp_echo);
    std::thread udp(run_udp_echo);

    tcp.join();
    udp.join();
}
