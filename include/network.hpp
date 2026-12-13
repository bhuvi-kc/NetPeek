#ifndef NETWORK_HPP
#define NETWORK_HPP

#include <string>

void runDnsLookup(const std::string& domain);
void runPortCheck(const std::string& domain, int port);

void runHttpCheck(const std::string& url);

#endif
