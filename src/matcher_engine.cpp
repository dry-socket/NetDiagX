#include "matcher_engine.hpp"
#include <iostream>
#include <vector>
#include <algorithm>
#include <thread>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <cstring>
#include <optional>
#include <mutex>

#pragma pack(push, 1)
struct OrderMsg {
    char side;      // 'B' = buy, 'S' = sell
    uint32_t id;    // order id
    double price;
    uint32_t qty;
};
#pragma pack(pop)

struct OrderBook {
    std::vector<OrderMsg> bids;
    std::vector<OrderMsg> asks;
    std::mutex mtx;
};

std::optional<std::pair<OrderMsg, OrderMsg>> try_match(OrderBook& book, const OrderMsg& incoming) {
    std::lock_guard<std::mutex> lock(book.mtx);

    if (incoming.side == 'B') {
        for (auto it = book.asks.begin(); it != book.asks.end(); ++it) {
            if (incoming.price >= it->price) {
                auto trade = std::make_pair(incoming, *it);
                book.asks.erase(it);
                return trade;
            }
        }
        book.bids.push_back(incoming);
    } else if (incoming.side == 'S') {
        for (auto it = book.bids.begin(); it != book.bids.end(); ++it) {
            if (incoming.price <= it->price) {
                auto trade = std::make_pair(*it, incoming);
                book.bids.erase(it);
                return trade;
            }
        }
        book.asks.push_back(incoming);
    }
    return std::nullopt;
}

void run_matcher_engine() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return;
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(9100);

    if (bind(server_fd, (sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(server_fd);
        return;
    }

    listen(server_fd, 4);
    std::cout << "[Matcher] Listening on port 9100...\n";

    OrderBook book;

    while (true) {
        sockaddr_in client{};
        socklen_t len = sizeof(client);
        int client_fd = accept(server_fd, (sockaddr*)&client, &len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        std::thread([client_fd, &book]() {
            OrderMsg msg{};
            while (true) {
                ssize_t n = recv(client_fd, &msg, sizeof(msg), 0);
                if (n <= 0) break;

                std::cout << "[Matcher] Order " << msg.id
                          << " " << (msg.side == 'B' ? "BUY " : "SELL ")
                          << msg.qty << " @ " << msg.price << "\n";

                auto trade = try_match(book, msg);
                if (trade) {
                    std::cout << "   [TRADE] BUY#" << trade->first.id
                              << " vs SELL#" << trade->second.id
                              << " @ " << trade->second.price << "\n";
                }
            }
            close(client_fd);
        }).detach();
    }
}
