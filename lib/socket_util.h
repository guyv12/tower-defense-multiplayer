#ifndef SOCKET_UTIL_H
#define SOCKET_UTIL_H

#include <sys/socket.h>
#include <arpa/inet.h>

//----------------------------- IP v4 ----------------------------
int create_tcp_ipv4_socket();

struct sockaddr_in *create_tcp_ipv4_address(const char const *ip, const unsigned int port_number);


#endif