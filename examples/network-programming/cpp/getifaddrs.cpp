// Adapted from the Chapter 4 getIfaceIP helper. See the repository README
// for the upstream source and the topic LICENSE for its MIT notice.

#include <ifaddrs.h>

#include <cstdio>
#include <iostream>

int main() {
    ifaddrs *head = nullptr;
    // Pass the address of head so getifaddrs can fill in the list pointer.
    if (getifaddrs(&head) == -1) {
        std::perror("getifaddrs");
        return 1;
    }

    unsigned row = 0;
    for (const ifaddrs *entry = head; entry != nullptr; entry = entry->ifa_next) {
        std::cout << ++row << ". " << entry->ifa_name << '\n';
    }

    freeifaddrs(head);
}
