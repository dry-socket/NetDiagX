#include <iostream>
#include <iomanip>
#include <cstring>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <net/ethernet.h>
#include <netpacket/packet.h>
#include <net/if.h>
#include <sys/socket.h>
#include <unistd.h>

#include "netdiagx/packet_analyzer.hpp"

static void print_mac(const uint8_t *mac) {
    std::cout << std::hex << std::setfill('0')
              << std::setw(2) << (int)mac[0] << ":"
              << std::setw(2) << (int)mac[1] << ":"
              << std::setw(2) << (int)mac[2] << ":"
              << std::setw(2) << (int)mac[3] << ":"
              << std::setw(2) << (int)mac[4] << ":"
              << std::setw(2) << (int)mac[5]
              << std::dec;
}

void run_packet_analyzer(const char* iface) {
    int sockfd = socket(AF_PACKET, SOCK_RAW, htons(ETH_P_ALL));
    if (sockfd < 0) {
        perror("socket");
        return;
    }

    // Bind to interface
    sockaddr_ll sll{};
    sll.sll_family = AF_PACKET;
    sll.sll_protocol = htons(ETH_P_ALL);
    sll.sll_ifindex = if_nametoindex(iface);
    if (sll.sll_ifindex == 0) {
        perror("if_nametoindex");
        close(sockfd);
        return;
    }
    if (bind(sockfd, (struct sockaddr*)&sll, sizeof(sll)) < 0) {
        perror("bind");
        close(sockfd);
        return;
    }

    std::cout << "[Analyzer] Capturing on " << iface << " ..." << std::endl;

    uint8_t buffer[65536];
    while (true) {
        ssize_t len = recvfrom(sockfd, buffer, sizeof(buffer), 0, nullptr, nullptr);
        if (len <= 0) continue;

        // Ethernet
        auto *eth = (struct ether_header*)buffer;
        std::cout << "[Ether] ";
        print_mac(eth->ether_shost);
        std::cout << " -> ";
        print_mac(eth->ether_dhost);
        std::cout << " type=0x" << std::hex << ntohs(eth->ether_type) << std::dec << std::endl;

        if (ntohs(eth->ether_type) == ETHERTYPE_IP) {
            auto *iph = (struct ip*)(buffer + sizeof(struct ether_header));
            char src[INET_ADDRSTRLEN], dst[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &iph->ip_src, src, sizeof(src));
            inet_ntop(AF_INET, &iph->ip_dst, dst, sizeof(dst));

            std::cout << "  [IP] " << src << " -> " << dst
                      << " proto=" << (int)iph->ip_p << std::endl;

            if (iph->ip_p == IPPROTO_TCP) {
                auto *tcph = (struct tcphdr*)(buffer + sizeof(struct ether_header) + iph->ip_hl*4);
                std::cout << "    [TCP] " << ntohs(tcph->source)
                          << " -> " << ntohs(tcph->dest);
                if (tcph->syn) std::cout << " SYN";
                if (tcph->ack) std::cout << " ACK";
                if (tcph->fin) std::cout << " FIN";
                if (tcph->rst) std::cout << " RST";
                std::cout << std::endl;
            } else if (iph->ip_p == IPPROTO_UDP) {
                auto *udph = (struct udphdr*)(buffer + sizeof(struct ether_header) + iph->ip_hl*4);
                std::cout << "    [UDP] " << ntohs(udph->source)
                          << " -> " << ntohs(udph->dest)
                          << " len=" << ntohs(udph->len) << std::endl;
            }
        }
    }

    close(sockfd);
}
