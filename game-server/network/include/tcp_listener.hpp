#pragma once

#ifndef TCP_LISTENER_HPP
#define TCP_LISTENER_HPP

#include "tcp_socket.hpp"
#include "client_connection.hpp"

#include <string>

class tcp_listener {
public:
    tcp_listener::tcp_listener(const std::string& ip, const uint16_t port, const int max_connections);

    client_connection accept() const;

private:
    tcp_socket _socket;
};

#endif // TCP_LISTENER_HPP