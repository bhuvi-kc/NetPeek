
#include <iostream>
#include <string>
#include "network.hpp"

void showHelp() {
    std::cout << R"(
  NETPEEK v1.0
  Network Diagnostics CLI

  Usage:
    netpeek check <domain>
    netpeek dns <domain>
    netpeek port <domain> <port>
    netpeek http <url>
    netpeek help

)";
}

int main(int argc, char* argv[]) {

    if (argc < 2) {
        showHelp();
        return 0;
    }

    std::string command = argv[1];

    if (command == "help") {
        showHelp();
    }
    else if (command == "check") {
        if (argc < 3) {
            std::cerr << "Usage: netpeek check <domain>\n";
            return 1;
        }

        std::string domain = argv[2];

        std::cout << "\n========== NETPEEK ==========\n";
        std::cout << "Checking: " << domain << "\n";

        runDnsLookup(domain);
        runPortCheck(domain, 443);
        runHttpCheck("https://" + domain);

        std::cout << "\n========== COMPLETE ==========\n";
    }
    else if (command == "dns") {
        if (argc < 3) {
            std::cerr << "Usage: netpeek dns <domain>\n";
            return 1;
        }

        runDnsLookup(argv[2]);
    }
    else if (command == "port") {
        if (argc < 4) {
            std::cerr << "Usage: netpeek port <domain> <port>\n";
            return 1;
        }

        try {
            int port = std::stoi(argv[3]);

            if (port < 1 || port > 65535) {
                std::cerr << "Port must be between 1 and 65535.\n";
                return 1;
            }

            runPortCheck(argv[2], port);
        }
        catch (...) {
            std::cerr << "Invalid port number.\n";
            return 1;
        }
    }
    else if (command == "http") {
        if (argc < 3) {
            std::cerr << "Usage: netpeek http <url>\n";
            return 1;
        }

        runHttpCheck(argv[2]);
    }
    else {
        std::cerr << "Unknown command: " << command << "\n";
        showHelp();
        return 1;
    }

    return 0;
}
