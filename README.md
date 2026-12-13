# NetPeek

A lightweight network diagnostics CLI built with **C++17**, **POSIX sockets**, and **libcurl**.

NetPeek helps inspect DNS resolution, TCP connectivity, and HTTP response performance directly from your terminal.

## Features

- **DNS Lookup** — Resolve domain names into IPv4 and IPv6 addresses.
- **TCP Port Check** — Check whether a TCP port is reachable.
- **HTTP Diagnostics** — Retrieve HTTP status codes and measure request latency.
- **Combined Diagnostics** — Run DNS, TCP, and HTTP checks with a single command.

## Tech Stack

- C++17
- CMake
- POSIX Sockets
- libcurl
- Linux

## Installation

### Prerequisites

- GCC / G++
- CMake
- libcurl development libraries

On Ubuntu:

```bash
sudo apt update
sudo apt install build-essential cmake libcurl4-openssl-dev
```

### Build

```bash
git clone https://github.com/YOUR_USERNAME/NetPeek.git
cd NetPeek

cmake -S . -B build
cmake --build build
```

## Usage

### Full diagnostics

```bash
./build/netpeek check google.com
```

### DNS lookup

```bash
./build/netpeek dns google.com
```

### TCP port check

```bash
./build/netpeek port google.com 443
```

### HTTP diagnostics

```bash
./build/netpeek http https://google.com
```

### Help

```bash
./build/netpeek help
```

## Project Structure

```text
NetPeek/
├── include/
│   └── network.hpp
├── src/
│   ├── main.cpp
│   ├── dns.cpp
│   ├── port.cpp
│   └── http.cpp
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Current Status

- [x] DNS resolution
- [x] TCP port connectivity checks
- [x] HTTP status and latency checks
- [x] Combined diagnostics command
- [ ] Improved terminal formatting and colors
- [ ] Additional network diagnostics

## License

MIT License (to be added).
