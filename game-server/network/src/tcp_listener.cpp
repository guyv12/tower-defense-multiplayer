#include "tcp_listener.hpp"
#include <utility>
#include <stdexcept>

tcp_listener::tcp_listener(const std::string& ip, const uint16_t port, const int max_connections) {
    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    if (inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) <= 0)
        throw std::runtime_error("Invalid IP address");

    _socket.disable_buffering();
    _socket.allow_address_reuse();

    if (bind(_socket.fd(), reinterpret_cast<sockaddr *>(&addr), sizeof(addr)) < 0)
        throw std::runtime_error("Failed to bind a tcp listener socket");

    if (listen(_socket.fd(), max_connections))
        throw std::runtime_error("Failed to listen on a tcp listener socket");
}

client_connection tcp_listener::accept() const {
    sockaddr_in addr{};
    size_t addr_size = sizeof(addr);

    int socket_fd = ::accept(_socket.fd(), reinterpret_cast<sockaddr *>(&addr), reinterpret_cast<socklen_t *>(&addr_size));
    if (socket_fd == -1)
        throw std::runtime_error("Failed to accept a client connection");

    char ip_buffer[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &addr.sin_addr, ip_buffer, sizeof(ip_buffer));

    uint16_t port = ntohs(addr.sin_port);

    return client_connection(tcp_socket(socket_fd), std::string(ip_buffer), port);
}