#include "response.h"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

HttpResponse::HttpResponse()
    : statusCode_(200)
    , statusText_(statusTextForCode(200)) {
    setHeader("Content-Type", "text/plain; charset=UTF-8");
}

void HttpResponse::setStatusCode(int code) {
    statusCode_ = code;
    statusText_ = statusTextForCode(code);
}

void HttpResponse::setHeader(const std::string& name, const std::string& value) {
    headers_[name] = value;
}

void HttpResponse::setBody(const std::string& body) {
    body_ = body;
    setHeader("Content-Length", std::to_string(body_.size()));
}

void HttpResponse::serveFile(const std::string& filepath) {
    std::string path = filepath;
    if (!path.empty() && path.front() == '/') {
        path.erase(0, 1);
    }
    if (path.empty()) {
        path = "index.html";
    }

    fs::path fullPath = fs::path("www") / path;
    
    // Nếu file không tồn tại và không có extension, thử thêm .html
    if (!fs::exists(fullPath) && fullPath.extension().empty()) {
        fullPath = fs::path("www") / (path + ".html");
    }

    if (!fs::exists(fullPath) || !fs::is_regular_file(fullPath)) {
        setStatusCode(404);
        setHeader("Content-Type", "text/plain; charset=UTF-8");
        setBody("404 Not Found");
        return;
    }

    std::ifstream file(fullPath, std::ios::binary);
    if (!file.is_open()) {
        setStatusCode(500);
        setHeader("Content-Type", "text/plain; charset=UTF-8");
        setBody("500 Internal Server Error");
        return;
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();
    body_ = buffer.str();

    std::string extension = extensionFromPath(fullPath.string());
    setHeader("Content-Type", contentTypeForExtension(extension));
    setHeader("Content-Length", std::to_string(body_.size()));
}

std::string HttpResponse::toString() const {
    std::ostringstream response;
    response << "HTTP/1.1 " << statusCode_ << " " << statusText_ << "\r\n";
    for (const auto& [name, value] : headers_) {
        response << name << ": " << value << "\r\n";
    }
    response << "\r\n";
    response << body_;
    return response.str();
}

std::string HttpResponse::statusTextForCode(int code) {
    switch (code) {
        case 200:
            return "OK";
        case 201:
            return "Created";
        case 400:
            return "Bad Request";
        case 404:
            return "Not Found";
        case 500:
            return "Internal Server Error";
        default:
            return "Unknown";
    }
}

std::string HttpResponse::contentTypeForExtension(const std::string& extension) {
    if (extension == "html" || extension == "htm") {
        return "text/html; charset=UTF-8";
    }
    if (extension == "css") {
        return "text/css; charset=UTF-8";
    }
    if (extension == "js") {
        return "application/javascript";
    }
    if (extension == "jpg" || extension == "jpeg") {
        return "image/jpeg";
    }
    if (extension == "png") {
        return "image/png";
    }
    if (extension == "gif") {
        return "image/gif";
    }
    return "application/octet-stream";
}

std::string HttpResponse::extensionFromPath(const std::string& path) {
    fs::path p(path);
    std::string ext = p.extension().string();
    if (!ext.empty() && ext.front() == '.') {
        ext.erase(0, 1);
    }
    for (auto& c : ext) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return ext;
}
