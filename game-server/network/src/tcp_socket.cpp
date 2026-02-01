#include "tcp_socket.hpp"
#include <utility>
#include <stdexcept>
#include <netinet/tcp.h>
#include <unistd.h>

tcp_socket::tcp_socket() {
    _fd = socket(AF_INET, SOCK_STREAM, 0);
    if (_fd == -1) 
        throw std::runtime_error("Failed to create a tcp socket");

    const int opt = 1;
    setsockopt(_fd, IPPROTO_TCP, TCP_NODELAY, &opt, sizeof(opt)); // disable buffering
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

void tcp_socket::allow_address_reuse() {
    const int opt = 1;
    setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
}

void tcp_socket::_close_fd() noexcept {
    if (_fd == -1)
        return;

    close(_fd);
    _fd = -1;
}