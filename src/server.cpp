#include "server.h"
#include "parser.h"
#include "response.h"
#include "logger.h"

#include <csignal>

static HttpServer* gHttpServerInstance = nullptr;

static void signalHandler(int signal) {
    if (signal == SIGINT && gHttpServerInstance) {
        Logger::instance().info("Ctrl+C detected, shutting down server...");
        gHttpServerInstance->stop();
    }
}

HttpServer::HttpServer(unsigned short port, size_t threadCount)
    : port_(port)
    , serverSocket_(true)
    , threadPool_(threadCount)
    , running_(false) {
    std::signal(SIGINT, signalHandler);
    gHttpServerInstance = this;
    initializeSocket();
}

HttpServer::~HttpServer() {
    stop();
    threadPool_.shutdown();
}

void HttpServer::addRoute(const std::string& method, const std::string& path, Router::Handler handler) {
    router_.addRoute(method, path, std::move(handler));
}

bool HttpServer::initializeSocket() {
    if (!serverSocket_.bind(port_)) {
        Logger::instance().error("HttpServer failed to bind to port " + std::to_string(port_));
        return false;
    }
    if (!serverSocket_.listen(5)) {
        Logger::instance().error("HttpServer failed to listen on port " + std::to_string(port_));
        return false;
    }
    Logger::instance().info("HttpServer listening on port " + std::to_string(port_));
    return true;
}

bool HttpServer::run() {
    if (!serverSocket_.isValid()) {
        Logger::instance().error("HttpServer cannot run because server socket is invalid");
        return false;
    }

    running_ = true;
    Logger::instance().info("HttpServer started");

    while (running_) {
        TcpSocket client = serverSocket_.accept();
        if (!client.isValid()) {
            if (!running_) {
                break;
            }
            Logger::instance().warning("Failed to accept client connection");
            continue;
        }

        auto clientPtr = std::make_shared<TcpSocket>(std::move(client));
        threadPool_.enqueue([this, clientPtr]() {
            std::string rawRequest = clientPtr->receive();
            if (rawRequest.empty()) {
                Logger::instance().warning("Empty request received, closing client connection");
                return;
            }

            HttpRequest request(rawRequest);
            HttpResponse response = router_.route(request);
            std::string responseData = response.toString();

            if (!clientPtr->send(responseData)) {
                Logger::instance().error("Failed to send response to client");
            }
        });
    }

    threadPool_.shutdown();
    Logger::instance().info("HttpServer stopped");
    return true;
}

void HttpServer::stop() noexcept {
    running_ = false;
    serverSocket_.close();
}
