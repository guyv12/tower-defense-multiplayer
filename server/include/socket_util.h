#ifndef SOCKET_UTIL_H
#define SOCKET_UTIL_H

#include <sys/socket.h>
#include <arpa/inet.h>

//----------------------------- IP v4 ----------------------------

/* returns socket file descriptor on success, returns -1 on failure */
int create_tcp_ipv4_socket();

/* returns configured socket address on success, returns NULL on failure */
struct sockaddr_in *create_tcp_ipv4_address(const char const *ip, const unsigned int port_number);


#endif