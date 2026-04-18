# Simple HTTP Client in C

A minimal HTTP client built from scratch in C using raw TCP sockets. 
No external libraries (like libcurl) are used—just standard POSIX sockets.

## Features
- Resolves domain names to IP addresses (`gethostbyname`)
- Establishes TCP connections
- Sends raw HTTP/1.1 GET requests
- Receives and prints HTTP responses (headers + body)
- Proper error handling and resource cleanup

## How to Build
Requires a standard C compiler (gcc or clang) and a POSIX-compatible system (Linux, macOS, WSL).

```bash
gcc -o http_client http_client.c
