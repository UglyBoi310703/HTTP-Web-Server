#pragma once

#include <string>
#include <unordered_map>

class HttpRequest {
public:
    HttpRequest() = default;
    explicit HttpRequest(const std::string& rawRequest);

    const std::string& method() const noexcept;
    const std::string& uri() const noexcept;
    const std::string& version() const noexcept;
    const std::unordered_map<std::string, std::string>& headers() const noexcept;
    std::string getHeader(const std::string& name) const;

    bool parse(const std::string& rawRequest);

private:
    std::string method_;
    std::string uri_;
    std::string version_;
    std::unordered_map<std::string, std::string> headers_;

    static std::string trim(const std::string& value);
    static std::string normalizeHeaderName(const std::string& name);
};
