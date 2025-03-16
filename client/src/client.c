#include "client.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>


void client_connect(const char const *ip, const unsigned int port_number)
{
    // client socket construction
    int socket_fd = create_tcp_ipv4_socket();
    assert(socket_fd != -1);
	struct sockaddr_in *addr = create_tcp_ipv4_address(ip, port_number);
    assert(addr);

    // connect to the socket and send message
	if (connect(socket_fd, (struct sockaddr *)addr, sizeof(*addr)) == 0)
		printf("connection established\n");

    char *message = "I am not but a client sending a humble message\n";
    send(socket_fd, message, strlen(message), 0);
}