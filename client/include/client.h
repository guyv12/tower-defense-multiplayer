#ifndef CLIENT_H
#define CLIENT_H


struct sockaddr_in *create_tcp_ipv4_socket(const char *ip, const unsigned int port_number);

#endif