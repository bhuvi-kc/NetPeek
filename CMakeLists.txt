
cmake_minimum_required(VERSION 3.16)

project(NetPeek
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(CURL REQUIRED)

add_executable(netpeek
    src/main.cpp
    src/dns.cpp
    src/port.cpp
    src/http.cpp
)

target_include_directories(netpeek PRIVATE include)

target_link_libraries(netpeek
    PRIVATE CURL::libcurl
)
