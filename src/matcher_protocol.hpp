#pragma once
#include <cstdint>

#pragma pack(push, 1)
struct OrderMsg {
    char side;      // 'B' = buy, 'S' = sell
    uint32_t id;    // order id
    double price;
    uint32_t qty;
};
#pragma pack(pop)
