#include "game_client.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>


void client_connect(const char *const ip, const unsigned int port_number)
{
    // client socket construction
    int socket_fd = create_tcp_ipv4_socket();
    assert(socket_fd != -1);
	struct sockaddr_in tcp_addr;
    int result = create_ipv4_address(&tcp_addr, ip, port_number);
    assert(result != -1);

    // connect to the socket and send message
	if (connect(socket_fd, (struct sockaddr *)&tcp_addr, sizeof(tcp_addr)) == 0)
		printf("connection established\n");

    // UDP socket setup
    int udp_socket_fd = create_udp_ipv4_socket();
    assert(udp_socket_fd != -1);
    struct sockaddr_in udp_addr;
    result = create_ipv4_address(&udp_addr, ip, port_number);
    assert(result != -1);
    bind(udp_socket_fd, (struct sockaddr *)&udp_addr, sizeof(udp_addr));
    ssize_t udp_sent = sendto(udp_socket_fd, "OK", 2, 0, (struct sockaddr *)&udp_addr, sizeof(udp_addr));

    char *line = NULL;
    size_t line_size = 0;
    printf("Input data or smth\n");

    char buffer[1024];

    while(true)
    {
        ssize_t char_count = getline(&line, &line_size, stdin);
        ssize_t amount_sent = send(socket_fd, line, char_count, 0);

        struct sockaddr_in server_addr;
        socklen_t addr_len = sizeof(server_addr);

        int recv_len = recvfrom(udp_socket_fd, buffer, 1024, 0, (struct sockaddr *)&server_addr, &addr_len);
        printf("%s", buffer);

        if(!strncmp(line, "exit", 4))
            break;
    }
}