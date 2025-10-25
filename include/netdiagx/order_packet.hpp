#pragma once
#include <cstdint>
#include <chrono>

#pragma pack(push, 1)
struct OrderPacket {
    uint32_t id;
    char side;        // 'B' or 'S'
    uint32_t quantity;
    float price;
    std::chrono::high_resolution_clock::time_point send_time;
    std::chrono::high_resolution_clock::time_point recv_time;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct CancelPacket {
    uint32_t id;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct HeartbeatPacket {
    uint64_t timestamp;
};
#pragma pack(pop)
