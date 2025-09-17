#include <iostream>
#include <string>

#include "netdiagx/echo_server.hpp"
#include "netdiagx/packet_analyzer.hpp"
#include "matcher_engine.hpp"

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: netdiagx --mode [echo|analyzer|matcher]\n";
        return 1;
    }

    std::string mode = argv[1];

    if (mode == "echo") {
        run_echo_server();
    } else if (mode == "analyzer") {
        if (argc < 3) {
            std::cerr << "Analyzer requires an interface (e.g., eth0)\n";
            return 1;
        }
        run_packet_analyzer(argv[2]);
    } else if (mode == "matcher") {
        run_matcher_engine();
    } else {
        std::cerr << "Unknown mode: " << mode << "\n";
        return 1;
    }

    return 0;
}
