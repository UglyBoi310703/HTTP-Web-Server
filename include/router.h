#pragma once

#include "parser.h"
#include "response.h"

#include <functional>
#include <map>
#include <string>

class Router {
public:
    using Handler = std::function<HttpResponse(const HttpRequest&)>;

    void addRoute(const std::string& method, const std::string& path, Handler handler);
    HttpResponse route(const HttpRequest& request) const;

private:
    std::map<std::pair<std::string, std::string>, Handler> routes_;

    static std::string normalizeMethod(const std::string& method);
    static std::string normalizePath(const std::string& path);
};
