#pragma once
#include <cstdint>

#pragma pack(push, 1)
struct ProtocolHeader {
    uint16_t type;     // 1 = Order, 2 = Cancel, 3 = Heartbeat
    uint16_t length;   // total packet size (header + payload)
    uint32_t seqno;    // sequence number
};
#pragma pack(pop)

