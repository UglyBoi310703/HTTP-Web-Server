#include "parser.h"

#include <algorithm>
#include <sstream>

HttpRequest::HttpRequest(const std::string& rawRequest) {
    parse(rawRequest);
}

const std::string& HttpRequest::method() const noexcept {
    return method_;
}

const std::string& HttpRequest::uri() const noexcept {
    return uri_;
}

const std::string& HttpRequest::version() const noexcept {
    return version_;
}

const std::unordered_map<std::string, std::string>& HttpRequest::headers() const noexcept {
    return headers_;
}

std::string HttpRequest::getHeader(const std::string& name) const {
    auto it = headers_.find(normalizeHeaderName(name));
    if (it != headers_.end()) {
        return it->second;
    }
    return {};
}

bool HttpRequest::parse(const std::string& rawRequest) {
    headers_.clear();
    method_.clear();
    uri_.clear();
    version_.clear();

    std::istringstream stream(rawRequest);
    std::string line;

    if (!std::getline(stream, line)) {
        return false;
    }

    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    std::istringstream requestLine(line);
    if (!(requestLine >> method_ >> uri_ >> version_)) {
        return false;
    }

    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) {
            break;
        }

        auto colonPos = line.find(':');
        if (colonPos == std::string::npos) {
            continue;
        }

        std::string name = trim(line.substr(0, colonPos));
        std::string value = trim(line.substr(colonPos + 1));
        if (!name.empty()) {
            headers_[normalizeHeaderName(name)] = value;
        }
    }

    return true;
}

std::string HttpRequest::trim(const std::string& value) {
    size_t start = 0;
    while (start < value.size() && std::isspace(static_cast<unsigned char>(value[start]))) {
        ++start;
    }

    size_t end = value.size();
    while (end > start && std::isspace(static_cast<unsigned char>(value[end - 1]))) {
        --end;
    }

    return value.substr(start, end - start);
}

std::string HttpRequest::normalizeHeaderName(const std::string& name) {
    std::string normalized;
    normalized.reserve(name.size());
    for (char c : name) {
        normalized.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    }
    return normalized;
}
