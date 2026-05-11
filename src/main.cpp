#include "logger.h"
#include "response.h"
#include "server.h"

#include <thread>

int main() {
    Logger::instance().info("Starting HTTP server...");

    HttpServer server(8080, std::thread::hardware_concurrency());

    server.addRoute("GET", "/api/data", [](const HttpRequest&) {
        HttpResponse response;
        response.setStatusCode(200);
        response.setHeader("Content-Type", "application/json; charset=UTF-8");
        response.setBody("{\"message\":\"Hello from API\",\"status\":\"ok\"}");
        return response;
    });

    server.addRoute("GET", "/api/hello", [](const HttpRequest&) {
        HttpResponse response;
        response.setStatusCode(200);
        response.setHeader("Content-Type", "text/plain; charset=UTF-8");
        response.setBody("Hello from cpp-http-server");
        return response;
    });

    if (!server.run()) {
        Logger::instance().error("HttpServer failed to start");
        return 1;
    }

    return 0;
}
