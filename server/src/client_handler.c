#include "client_handler.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *client_handler(void *arg)
{
    IP4Client *client = (IP4Client *)arg;
	
    printf(">> client thread started for fd: %d\n", client->tcp_sfd);

	submit_events(client);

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
    	printf("response was : %s\n", buffer);
	}

	// Error Handling

	return 1;
}


int submit_events(IP4Client *const client)
{
	char buffer[1024] = {};
	while(true)
	{
		ssize_t amount_recieved = recv(client->tcp_sfd, buffer, 1024, 0);
		
		Event event;
		event.client_id = client->id;

		//TODO parse events
		event.type = MOVE;
		MoveArgs *args = malloc(sizeof(MoveArgs));
		args->x = (int)buffer[1];
		args->y = (int)buffer[2];
		event.args = args;
		
		submit(client->event_queue, event);
		memset(buffer, 0, 1024);
	}

	// Error Handling

	return 1;
}