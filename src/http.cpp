#include "network.hpp"

#include <iostream>
#include <curl/curl.h>

static size_t discardResponse(
    void* contents,
    size_t size,
    size_t nmemb,
    void* userData
) {
    return size * nmemb;
}

void runHttpCheck(const std::string& url) {
    CURL* curl = curl_easy_init();

    if (!curl) {
        std::cerr << "Failed to initialize HTTP client.\n";
        return;
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, discardResponse);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    CURLcode result = curl_easy_perform(curl);

    if (result != CURLE_OK) {
        std::cerr << "HTTP request failed: "
                  << curl_easy_strerror(result) << "\n";
        curl_easy_cleanup(curl);
        return;
    }

    long responseCode = 0;
    double totalTime = 0;

    curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &responseCode);
    curl_easy_getinfo(curl, CURLINFO_TOTAL_TIME, &totalTime);

    std::cout << "\nHTTP results for " << url << ":\n";
    std::cout << "  Status: " << responseCode << "\n";
    std::cout << "  Latency: " << totalTime * 1000 << " ms\n";

    curl_easy_cleanup(curl);
}

