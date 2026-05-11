#pragma once

#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

class TcpSocket {
public:
    explicit TcpSocket(bool server = false);
    TcpSocket(TcpSocket&& other) noexcept;
    TcpSocket& operator=(TcpSocket&& other) noexcept;
    ~TcpSocket();

    bool bind(unsigned short port);
    bool listen(int backlog = 5);
    TcpSocket accept();
    bool send(const std::string& data);
    std::string receive(size_t maxBytes = 4096);
    bool isValid() const noexcept;
    void close();

private:
    SOCKET socket_;
    bool ownsSocket_;
    bool ownsWsa_;
    bool startupOk_;

    void closeSocket() noexcept;
};
