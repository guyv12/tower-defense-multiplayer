#include "server.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

void on()
{
	// server socket construction
    int server_socket_fd = create_tcp_ipv4_socket();
	assert(server_socket_fd != -1);
	struct sockaddr_in *server_addr = create_tcp_ipv4_address(IP_ANY, PORT_NUMBER);
	assert(server_addr);

	// bind the server to the created socket, and listen up to connection requests
	if (bind(server_socket_fd, (struct sockaddr *)server_addr, sizeof(*server_addr)) == 0)
		printf("connection established\n");

	listen(server_socket_fd, 10);

	struct sockaddr_in client_addr;
	int client_addr_size = sizeof(struct sockaddr_in);
	int client_socket_fd = accept(server_socket_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_size);

    char buffer[1024] = {};

    recv(client_socket_fd, buffer, 1024, 0);

    printf("response was : %s", buffer);
}