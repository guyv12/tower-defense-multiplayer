#include "game_client.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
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

    char *line = NULL;
    size_t line_size = 0;
    printf("Input data or smth\n");

    while(true)
    {
        ssize_t char_count = getline(&line, &line_size, stdin);
        ssize_t amount_sent = send(socket_fd, line, char_count, 0);

        if(!strncmp(line, "exit", 4))
            break;
    }
}