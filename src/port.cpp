#include "network.hpp"

#include <iostream>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <cerrno>
#include <cstring>

void runPortCheck(const std::string& domain, int port) {
    addrinfo hints{};
    addrinfo* results = nullptr;

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    std::string service = std::to_string(port);

    int status = getaddrinfo(
        domain.c_str(),
        service.c_str(),
        &hints,
        &results
    );

    if (status != 0) {
        std::cerr << "DNS resolution failed: "
                  << gai_strerror(status) << "\n";
        return;
    }

    bool connected = false;

    for (addrinfo* current = results;
         current != nullptr;
         current = current->ai_next) {

        int sock = socket(
            current->ai_family,
            current->ai_socktype,
            current->ai_protocol
        );

        if (sock < 0) continue;

        int flags = fcntl(sock, F_GETFL, 0);
        fcntl(sock, F_SETFL, flags | O_NONBLOCK);

        int result = connect(
            sock,
            current->ai_addr,
            current->ai_addrlen
        );

        if (result == 0) {
            connected = true;
        } else if (errno == EINPROGRESS) {
            pollfd pfd{};
            pfd.fd = sock;
            pfd.events = POLLOUT;

            if (poll(&pfd, 1, 3000) > 0) {
                int error = 0;
                socklen_t len = sizeof(error);

                getsockopt(
                    sock, SOL_SOCKET, SO_ERROR,
                    &error, &len
                );

                connected = (error == 0);
            }
        }

        close(sock);

        if (connected) break;
    }

    freeaddrinfo(results);

    if (connected) {
        std::cout << "[OPEN] " << domain
                  << ":" << port << "\n";
    } else {
        std::cout << "[CLOSED/FILTERED] " << domain
                  << ":" << port << "\n";
    }
}
