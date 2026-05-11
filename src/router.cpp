#include "router.h"
#include "logger.h"

#include <algorithm>
#include <cctype>

namespace fs = std::filesystem;

void Router::addRoute(const std::string& method, const std::string& path, Handler handler) {
    auto key = std::make_pair(normalizeMethod(method), normalizePath(path));
    routes_[key] = std::move(handler);
    Logger::instance().info("Route registered: " + method + " " + path);
}

HttpResponse Router::route(const HttpRequest& request) const {
    std::string method = normalizeMethod(request.method());
    std::string path = normalizePath(request.uri());
    auto key = std::make_pair(method, path);

    auto it = routes_.find(key);
    if (it != routes_.end()) {
        Logger::instance().info("Routing to handler: " + request.method() + " " + request.uri());
        return it->second(request);
    }

    if (method == "GET") {
        Logger::instance().info("Routing to static file: " + request.uri());
        HttpResponse response;
        std::string filePath = request.uri();
        if (filePath == "/") {
            filePath = "/index.html";
        }
        response.serveFile(filePath);
        return response;
    }

    Logger::instance().warning("Route not found: " + request.method() + " " + request.uri());
    HttpResponse response;
    response.setStatusCode(404);
    response.setHeader("Content-Type", "text/plain; charset=UTF-8");
    response.setBody("404 Not Found");
    return response;
}

std::string Router::normalizeMethod(const std::string& method) {
    std::string normalized = method;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::toupper);
    return normalized;
}

std::string Router::normalizePath(const std::string& path) {
    if (path.empty()) {
        return "/";
    }
    if (path[0] != '/') {
        return "/" + path;
    }
    return path;
}
