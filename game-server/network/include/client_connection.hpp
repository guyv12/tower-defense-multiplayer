#pragma once

#ifndef CLIENT_CONECTION_HPP
#define CLIENT_CONECTION_HPP

#include "tcp_socket.hpp"
#include <string>

struct client_connection {
    int id;

    tcp_socket socket;
      
    std::string ip;
    uint16_t port;

    client_connection(tcp_socket&& socket, std::string ip, uint16_t port) 
    : socket(std::move(socket)),
      ip(std::move(ip)), 
      port(port) {}
};

#endif // CLIENT_CONECTION_HPP