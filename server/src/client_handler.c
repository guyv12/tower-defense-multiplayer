#include "client_handler.h"

#include <stdio.h>
#include <string.h>

void *client_handler(void *arg)
{
    IP4Client *client = (IP4Client *)arg;
	
    printf(">> client thread started for fd: %d\n", client->tcp_sfd);

	recv_print(client);

    clear_client(client);
    
    return NULL;
}


int recv_print(IP4Client *const client)
{
	char buffer[1024] = {};
	while(true)
	{
		ssize_t amount_recieved = recv(client->tcp_sfd, buffer, 1024, 0);

		if (amount_recieved == 0)
			return 0;

		if (amount_recieved >= 1024)
			break;

		buffer[amount_recieved] = '\0';
    	printf("response was : %s", buffer);

		sendto(client->server_udp_sfd, buffer, strlen(buffer), 0, (struct sockaddr *)&client->udp_addr, sizeof(client->udp_addr));
	}

	// Error Handling

	return 1;
}