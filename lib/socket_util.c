#include "socket_util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int create_tcp_ipv4_socket()
{
    return socket(AF_INET, SOCK_STREAM, 0);
}


struct sockaddr_in *create_tcp_ipv4_address(const char const *ip, const unsigned int port_number)
{
    // construct the address
    struct sockaddr_in *addr = malloc(sizeof(struct sockaddr_in));
    if (!addr)
        return NULL;

    addr->sin_family = AF_INET;
    addr->sin_port = htons(port_number);

    if(!ip || strlen(ip) == 0)
        addr->sin_addr.s_addr = INADDR_ANY;

    else
        inet_pton(AF_INET, ip, &addr->sin_addr.s_addr);

    return addr;
}