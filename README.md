# NetDiagX 🌐

Multi-mode **network diagnostic and protocol demo tool** written in C++17 for Linux.  
Designed to showcase skills in:

- 🟩 Linux application development
- 🟩 C/C++17 (modern features)
- 🟩 Expert socket programming (TCP/UDP/raw)
- 🟩 Ethernet packet parsing (validated with Wireshark)
- 🟩 TCP/IP protocol knowledge
- 🟩 End-to-end project building & testing (unit + integration)

---

## 🚀 Modes

### 1. Echo Server
- 🟩 Tests RTT, jitter, throughput using TCP/UDP sockets.  
- Equivalent to lightweight `iperf/ping` for FTTx/Ethernet switch diagnostics.

### 2. Packet Analyzer
- 🟩 Captures raw Ethernet frames with AF_PACKET sockets.  
- 🟩 Parses Ethernet, IPv4, TCP/UDP headers.  
- 🟩 Validated against Wireshark captures.

### 3. Matching Engine (Bonus)
- 🟩 Implements a **custom binary protocol** over TCP.  
- 🟩 Demonstrates low-latency struct packing, endian handling, and socket I/O.  
- Framed as “embedded protocol design skills” relevant to FTTx control-plane.

---

## 🧪 Tests
- 🟩 Unit tests with GoogleTest.  
- 🟩 Integration tests: echo RTT check, analyzer header validation, matcher order flows.  

---

## 🔧 Build & Run

```bash
# Build
mkdir build && cd build
cmake ..
make

# Run echo server
./netdiagx echo

# Run packet analyzer
sudo ./netdiagx analyzer

# Run matcher engine
./netdiagx matcher
