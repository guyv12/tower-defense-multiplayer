#include "socket_util.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>


int create_tcp_ipv4_socket()
{
    return socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
}


int create_tcp_ipv4_address(struct sockaddr_in *config_address, const char *const ip, const unsigned int port_number)
{
    if(!config_address)
        goto ErrorHandler;

    // construct the address
    config_address->sin_family = AF_INET;
    config_address->sin_port = htons(port_number);

    if(!ip || strlen(ip) == 0)
        config_address->sin_addr.s_addr = htonl(INADDR_ANY);

    else
        inet_pton(AF_INET, ip, &config_address->sin_addr.s_addr);

    return 0;

ErrorHandler:
    return -1;
}


int create_udp_ipv4_socket()
{
    return socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
}


int create_udp_ipv4_address(struct sockaddr_in *config_address, const char *const ip, const unsigned int port_number)
{

}