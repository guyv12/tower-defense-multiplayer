#include "client_handler.h"
#include "client.h"

#include <stdio.h>


void *client_handler(void *arg)
{
    IP4Client *client = (IP4Client *)arg;
	
    printf(">> client thread started for fd: %d\n", client->tcp_sfd);

	recv_print(client->tcp_sfd);

    clear_client(client);
    
    return NULL;
}


int recv_print(const int client_tcp_sfd)
{
	char buffer[1024] = {};
	while(true)
	{
		ssize_t amount_recieved = recv(client_tcp_sfd, buffer, 1024, 0);

		if (amount_recieved == 0)
			return 0;

		if (amount_recieved >= 1024)
			break;

		buffer[amount_recieved] = '\0';
    	printf("response was : %s", buffer);

	}

	// Error Handling

	return 1;
}