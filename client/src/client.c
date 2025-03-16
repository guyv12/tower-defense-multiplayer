#include "client.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>


struct sockaddr_in *create_tcp_ipv4_socket(const char *ip, const unsigned int port_number)
{
    // construct the address
    struct sockaddr_in *addr = malloc(sizeof(struct sockaddr_in));
    addr->sin_family = AF_INET;
    addr->sin_port = htons(port_number);
    inet_pton(AF_INET, ip, &addr->sin_addr.s_addr);

    return addr;
}