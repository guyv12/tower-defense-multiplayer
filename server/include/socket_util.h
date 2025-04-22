#ifndef SOCKET_UTIL_H
#define SOCKET_UTIL_H

#include <sys/socket.h>
#include <arpa/inet.h>

//----------------------------- IP v4 ----------------------------

//---------------- TCP ----------------

/* returns socket file descriptor on success, returns -1 on failure */
int create_tcp_ipv4_socket();

/* constructs the socket address returns 0 on success, returns -1 on failure */
int create_tcp_ipv4_address(struct sockaddr_in *config_address, const char *const ip, const unsigned int port_number);


//---------------- UDP ----------------

int create_udp_ipv4_socket();

int create_udp_ipv4_address();


#endif