#pragma once
#include <cstdint>

struct OrderPacket {
    uint64_t id;
    char side;        // 'B' or 'S'
    int quantity;
    double price;

    uint64_t send_ns; // timestamp when sent (nanoseconds since epoch)
    uint64_t recv_ns; // timestamp when received
};
