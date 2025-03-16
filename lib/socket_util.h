#ifndef SOCKET_UTIL_H
#define SOCKET_UTIL_H

#include <sys/socket.h>
#include <arpa/inet.h>


struct sockaddr_in *create_tcp_ipv4_socket(const char *ip, const unsigned int port_number);


#endif