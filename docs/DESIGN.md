# Design Notes

## Modes
1. Echo Server: Demonstrates TCP/UDP socket programming.
2. Packet Analyzer: Uses raw sockets to parse Ethernet/IP/TCP.
3. Matcher Engine: Implements a binary protocol + in-memory order book.

## Architecture
- Modular design: each mode has its own cpp/hpp
- Common utilities in `utils.hpp`
- Headers in `include/netdiagx` for clean interfaces
