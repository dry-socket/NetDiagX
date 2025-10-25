#pragma once
#include <netdiagx/order_packet.hpp>

void run_packet_analyzer(const char* iface);
void analyze_packet(const OrderPacket& pkt);
