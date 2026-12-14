// Adapted from the Chapter 4 getIfaceIP helper. See the repository README
// for the upstream source and the topic LICENSE for its MIT notice.

#include <ifaddrs.h>
#include <netdb.h>
#include <netinet/in.h>

#include <cstdio>
#include <iostream>
#include <string>

std::string getIfaceIP(const std::string &iface) {
    ifaddrs *head = nullptr;
    if (getifaddrs(&head) == -1) {
        std::perror("getifaddrs");
        return {};
    }

    char host[NI_MAXHOST]{};
    for (const ifaddrs *entry = head; entry != nullptr; entry = entry->ifa_next) {
        // Check the pointer before reading the address family.
        if (entry->ifa_addr && entry->ifa_addr->sa_family == AF_INET &&
            iface == entry->ifa_name) {
            const int status = getnameinfo(entry->ifa_addr, sizeof(sockaddr_in),
                                           host, sizeof(host), nullptr, 0, NI_NUMERICHOST);
            freeifaddrs(head);
            if (status != 0) {
                std::cerr << "getnameinfo: " << gai_strerror(status) << '\n';
                return {};
            }
            return host;
        }
    }

    freeifaddrs(head);
    return {};
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::cerr << "Usage: get_iface_ip <interface-name>\n";
        return 2;
    }

    const std::string iface = argv[1];
    const std::string ip = getIfaceIP(iface);
    if (ip.empty()) {
        std::cout << iface << ": no IPv4 address returned\n";
    } else {
        std::cout << iface << ": " << ip << '\n';
    }
}
