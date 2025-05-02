#include "client_handler.h"
#include "client.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *client_handler(void *arg)
{
    IP4Client *client = (IP4Client *)arg;
	
    printf(">> client thread started for fd: %d\n", client->tcp_sfd);
	submit_events(client);

	printf(">> client thread ended for fd: %d\n", client->tcp_sfd);
    clear_client(client);
    
    return NULL;
}


int submit_events(IP4Client *const client)
{
	Event event;
	event.client_id = client->id;

	char buffer[1024] = {};

	while(true)
	{
		ssize_t amount_recieved = recv(client->tcp_sfd, buffer, 1024, 0);

		int parse_result = parse_event(&event, buffer);
		memset(buffer, 0, 1024);
		
		if (parse_result == -1)
			continue;
			
		if (event.type == END)
			break;

		submit(&client->my_lobby->event_queue, event);
	}

	return 0;
}


// Test function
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
