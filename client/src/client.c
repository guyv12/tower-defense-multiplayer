#include "client.h"
#include <stdio.h>
#include <string.h>


void client_connect(const char const *ip, const unsigned int port_number)
{
    int socket_fd = create_tcp_ipv4_socket();
	struct sockaddr_in *addr = create_tcp_ipv4_address(ip, port_number);

	if (connect(socket_fd, (struct sockaddr *)addr, sizeof(*addr)) == 0)
		printf("es\n");

    char *message = "siema kurwa";
    send(socket_fd, message, strlen(message), 0);
}