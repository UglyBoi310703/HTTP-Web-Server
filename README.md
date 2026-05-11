# cpp-http-server

Cấu trúc dự án HTTP server C++ trên Windows.

## Thư mục

- `src/`: chứa mã nguồn C++
- `include/`: chứa header files
- `www/`: chứa tài nguyên web tĩnh
- `logs/`: chứa file log runtime

## Build

```bash
g++ src/main.cpp src/parser.cpp src/response.cpp src/socket.cpp src/logger.cpp src/server.cpp src/router.cpp src/thread_pool.cpp -Iinclude -o server -lws2_32 -std=c++17
```

## Chạy

```bash
./server
```
