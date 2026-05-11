#pragma once

#include "router.h"
#include "socket.h"
#include "thread_pool.h"

#include <atomic>
#include <thread>
#include <string>

class HttpServer {
public:
    explicit HttpServer(unsigned short port, size_t threadCount = std::thread::hardware_concurrency());
    ~HttpServer();

    void addRoute(const std::string& method, const std::string& path, Router::Handler handler);
    bool run();
    void stop() noexcept;

private:
    unsigned short port_;
    TcpSocket serverSocket_;
    ThreadPool threadPool_;
    Router router_;
    std::atomic<bool> running_;

    bool initializeSocket();
};
