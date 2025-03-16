#include "client.h"
#include <stdio.h>
#include <assert.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main(int argc , char *argv[])
{
	int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	struct sockaddr_in *addr = create_tcp_ipv4_socket("142.250.31.100", 80);

	if (connect(socket_fd, (struct sockaddr *)addr, sizeof(*addr)) == 0)
		printf("es\n");

	return 0;
}