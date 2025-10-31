# NetDiagX 🌐

Multi-mode **network diagnostic and protocol demo tool** written in C++17 for Linux.  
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
