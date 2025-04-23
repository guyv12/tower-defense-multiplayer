#include "client.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


//---------------------------------- Client Connection ---------------------------------

IP4Client *new_IP4Client(const IP4Server *const server, int tcp_sfd, struct sockaddr_in tcp_addr)
{
    IP4Client *new_client = malloc(sizeof(IP4Client));
    if (!new_client)
        goto ErrorHandler;


    new_client->tcp_sfd = tcp_sfd;
    new_client->tcp_addr = tcp_addr;

    /* Some initialization for udp connection */

    new_client->my_server = server;

    // signal to the program to attempt at freeing the pointer
    new_client->heap_alloc = true;

    return new_client;

ErrorHandler:
    return NULL;
}


void clear_client(IP4Client *const client)
{
    // check if the pointer exists
	if (!client)
        return;

    close(client->tcp_sfd);
    close(client->udp_sfd);

    if (client->heap_alloc)
        free(client);
}