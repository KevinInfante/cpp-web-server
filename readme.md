# Simple C++ Web Server | TCP | HTTP | HTML

## Description
This project implements a basic C++ HTTP/1.0 compliant web server using the POSIX sockets api.

- listen_unix.cpp : This file was compiled on Ubuntu with g++. Server tested on Firefox, Chrome, and curl.
- listen_windws.cpp : This file was compiled with mingw64 g++ on Windows. Server tested on Firefox, and Chrome.

### Note about usage
HTTP/1.0 requires a new TCP connection for every file sent. The current programs send one html file and a css file. Once the files are sent, the connections close and the program ends. If no request is made for the files, the program hangs while awaiting connections.

