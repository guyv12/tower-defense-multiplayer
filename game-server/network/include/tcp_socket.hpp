#pragma once

#ifndef TCP_SOCKET_H
#define TCP_SOCKET_H

#include <sys/socket.h>
#include <arpa/inet.h>
#include <span>

class tcp_socket {
public:
    tcp_socket();
    explicit tcp_socket(int existing_fd);

    ~tcp_socket();

    tcp_socket(const tcp_socket&) = delete;
    tcp_socket& operator=(const tcp_socket&) = delete;

    tcp_socket(tcp_socket&& other) noexcept;
    tcp_socket& operator=(tcp_socket&& other) noexcept;

    void send(std::span<const char> message) const;
    void recv(std::span<char> message) const;

    //----- getter -----
    int fd() const noexcept;

    //----- options -----
    void disable_buffering() const;
    void allow_address_reuse() const;
    

private:
    int _fd = -1;
    void _close_fd() noexcept;
};

#endif // TCP_SOCKET_H