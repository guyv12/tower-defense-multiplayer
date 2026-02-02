#include "tcp_socket.hpp"
#include <utility>
#include <stdexcept>
#include <netinet/tcp.h>
#include <unistd.h>

tcp_socket::tcp_socket() {
    _fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_fd == -1) 
        throw std::runtime_error("Failed to create a tcp socket");
}

tcp_socket::tcp_socket(int existing_fd) : _fd(existing_fd) {}

tcp_socket::~tcp_socket() {
    _close_fd();
}

tcp_socket::tcp_socket(tcp_socket&& other) noexcept : _fd(std::exchange(other._fd, -1)) {}

tcp_socket& tcp_socket::operator=(tcp_socket&& other) noexcept {
    if (this != &other) {
        _close_fd();
    
        _fd = std::exchange(other._fd, -1);
    }

    return *this;
}

int tcp_socket::fd() const noexcept { return _fd; }

void tcp_socket::disable_buffering() const {
    const int opt = 1;
    setsockopt(_fd, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt)); // disable buffering
}

void tcp_socket::allow_address_reuse() const {
    const int opt = 1;
    setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
}

void tcp_socket::send(std::span<const char> message) const {
    uint32_t packet_length = htonl(static_cast<uint32_t>(message.size()));

    if (::send(_fd, &packet_length, sizeof(packet_length), 0) < 0)
        throw std::runtime_error("Failed to send packet length");

    size_t total_sent = 0, data_size = message.size();
    while (total_sent < data_size) {
        ssize_t sent = ::send(_fd, message.data() + total_sent, data_size - total_sent, 0);

        if (sent < 0)
            throw std::runtime_error("Failed to send data packet");

        total_sent += sent;
    }
}

void tcp_socket::recv(std::span<char> message) const {
    size_t total_received = 0, data_size = message.size();
    while (total_received < data_size) {
        ssize_t received = :: recv(_fd, message.data() + total_received, data_size - total_received, 0);

        if (received == 0)
            throw std::runtime_error("Connection closed by peer");

        if (received < 0)
            throw std::runtime_error("Failed to receive data packet");

        total_received += received;
    }
}

void tcp_socket::_close_fd() noexcept {
    if (_fd == -1)
        return;

    close(_fd);
    _fd = -1;
}