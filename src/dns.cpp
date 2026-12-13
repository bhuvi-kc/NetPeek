#include "network.hpp"

#include <iostream>
#include <netdb.h>
#include <sys/socket.h>
#include <set>

void runDnsLookup(const std::string& domain) {
    addrinfo hints{};
    addrinfo* results = nullptr;

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int status = getaddrinfo(
        domain.c_str(),
        nullptr,
        &hints,
        &results
    );

    if (status != 0) {
        std::cerr << "DNS lookup failed: "
                  << gai_strerror(status) << "\n";
        return;
    }

    std::set<std::string> addresses;

    for (addrinfo* current = results;
         current != nullptr;
         current = current->ai_next) {

        char ip[NI_MAXHOST];

        int result = getnameinfo(
            current->ai_addr,
            current->ai_addrlen,
            ip,
            sizeof(ip),
            nullptr,
            0,
            NI_NUMERICHOST
        );

        if (result == 0) {
            addresses.insert(ip);
        }
    }

    std::cout << "\nDNS results for " << domain << ":\n";

    for (const auto& ip : addresses) {
        std::cout << "  " << ip << "\n";
    }

    freeaddrinfo(results);
}
