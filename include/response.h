#pragma once

#include <string>
#include <unordered_map>

class HttpResponse {
public:
    HttpResponse();

    void setStatusCode(int code);
    void setHeader(const std::string& name, const std::string& value);
    void setBody(const std::string& body);
    void serveFile(const std::string& filepath);
    std::string toString() const;

private:
    int statusCode_;
    std::string statusText_;
    std::unordered_map<std::string, std::string> headers_;
    std::string body_;

    static std::string statusTextForCode(int code);
    static std::string contentTypeForExtension(const std::string& extension);
    static std::string extensionFromPath(const std::string& path);
};
