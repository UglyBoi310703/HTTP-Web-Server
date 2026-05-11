#include "socket.h"
#include "logger.h"

#include <string>

TcpSocket::TcpSocket(bool server)
    : socket_(INVALID_SOCKET)
    , ownsSocket_(false)
    , ownsWsa_(false)
    , startupOk_(true) {
    if (server) {
        WSADATA wsaData;
        int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
        if (result != 0) {
            Logger::instance().error("WSAStartup failed: " + std::to_string(result));
            startupOk_ = false;
            return;
        }
        ownsWsa_ = true;
    }

    if (startupOk_) {
        socket_ = ::socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (socket_ == INVALID_SOCKET) {
            Logger::instance().error("Failed to create socket: " + std::to_string(WSAGetLastError()));
            startupOk_ = false;
            return;
        }
        ownsSocket_ = true;
        Logger::instance().info("TcpSocket created successfully");
    }
}

TcpSocket::TcpSocket(TcpSocket&& other) noexcept
    : socket_(other.socket_)
    , ownsSocket_(other.ownsSocket_)
    , ownsWsa_(other.ownsWsa_)
    , startupOk_(other.startupOk_) {
    other.socket_ = INVALID_SOCKET;
    other.ownsSocket_ = false;
    other.ownsWsa_ = false;
    other.startupOk_ = false;
}

TcpSocket& TcpSocket::operator=(TcpSocket&& other) noexcept {
    if (this != &other) {
        closeSocket();
        socket_ = other.socket_;
        ownsSocket_ = other.ownsSocket_;
        ownsWsa_ = other.ownsWsa_;
        startupOk_ = other.startupOk_;

        other.socket_ = INVALID_SOCKET;
        other.ownsSocket_ = false;
        other.ownsWsa_ = false;
        other.startupOk_ = false;
    }
    return *this;
}

TcpSocket::~TcpSocket() {
    closeSocket();
    if (ownsWsa_) {
        WSACleanup();
        Logger::instance().info("WSACleanup called");
    }
}

bool TcpSocket::bind(unsigned short port) {
    if (!startupOk_ || socket_ == INVALID_SOCKET) {
        Logger::instance().error("Cannot bind invalid socket");
        return false;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (::bind(socket_, reinterpret_cast<sockaddr*>(&serverAddr), sizeof(serverAddr)) == SOCKET_ERROR) {
        Logger::instance().error("Bind failed: " + std::to_string(WSAGetLastError()));
        return false;
    }

    Logger::instance().info("Socket bound to port " + std::to_string(port));
    return true;
}

bool TcpSocket::listen(int backlog) {
    if (!startupOk_ || socket_ == INVALID_SOCKET) {
        Logger::instance().error("Cannot listen on invalid socket");
        return false;
    }

    if (::listen(socket_, backlog) == SOCKET_ERROR) {
        Logger::instance().error("Listen failed: " + std::to_string(WSAGetLastError()));
        return false;
    }

    Logger::instance().info("Socket is listening");
    return true;
}

TcpSocket TcpSocket::accept() {
    if (socket_ == INVALID_SOCKET) {
        Logger::instance().error("Cannot accept with invalid socket");
        return TcpSocket(false);
    }

    sockaddr_in clientAddr{};
    int addrLen = sizeof(clientAddr);
    SOCKET clientSock = ::accept(socket_, reinterpret_cast<sockaddr*>(&clientAddr), &addrLen);
    if (clientSock == INVALID_SOCKET) {
        Logger::instance().error("Accept failed: " + std::to_string(WSAGetLastError()));
        return TcpSocket(false);
    }

    Logger::instance().info("Client connection accepted");
    TcpSocket client(false);
    client.socket_ = clientSock;
    client.ownsSocket_ = true;
    client.startupOk_ = true;
    return client;
}

bool TcpSocket::send(const std::string& data) {
    if (socket_ == INVALID_SOCKET) {
        Logger::instance().error("Cannot send on invalid socket");
        return false;
    }

    int bytesSent = ::send(socket_, data.c_str(), static_cast<int>(data.size()), 0);
    if (bytesSent == SOCKET_ERROR) {
        Logger::instance().error("Send failed: " + std::to_string(WSAGetLastError()));
        return false;
    }

    Logger::instance().info("Sent " + std::to_string(bytesSent) + " bytes");
    return true;
}

std::string TcpSocket::receive(size_t maxBytes) {
    if (socket_ == INVALID_SOCKET) {
        Logger::instance().error("Cannot receive on invalid socket");
        return {};
    }

    std::string buffer;
    buffer.resize(maxBytes);
    int bytesReceived = ::recv(socket_, buffer.data(), static_cast<int>(maxBytes), 0);
    if (bytesReceived == SOCKET_ERROR) {
        Logger::instance().error("Receive failed: " + std::to_string(WSAGetLastError()));
        return {};
    }

    if (bytesReceived == 0) {
        Logger::instance().warning("Connection closed by peer");
        return {};
    }

    buffer.resize(bytesReceived);
    Logger::instance().info("Received " + std::to_string(bytesReceived) + " bytes");
    return buffer;
}

bool TcpSocket::isValid() const noexcept {
    return socket_ != INVALID_SOCKET;
}

void TcpSocket::close() {
    closeSocket();
}

void TcpSocket::closeSocket() noexcept {
    if (ownsSocket_ && socket_ != INVALID_SOCKET) {
        closesocket(socket_);
        socket_ = INVALID_SOCKET;
        ownsSocket_ = false;
        Logger::instance().info("Socket closed");
    }
}
