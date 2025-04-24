#include "client.h"
#include "server.h"

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


//---------------------------------- Client Connection ---------------------------------

void construct_client_tcp_socket(IP4Client *const client, int tcp_sfd, struct sockaddr_in tcp_addr)
{
    client->tcp_sfd = tcp_sfd;
    client->tcp_addr = tcp_addr;
}


void construct_client_udp_address(IP4Client *const client, const IP4Server *const server)
{
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);

    int recv_len = recvfrom(server->udp_sfd, NULL, 0, 0, (struct sockaddr *)&client_addr, &addr_len);
    client->udp_addr = client_addr;

    client->server_udp_sfd = server->udp_sfd;
}


IP4Client *new_IP4Client(const IP4Server *const server, int tcp_sfd, struct sockaddr_in tcp_addr)
{
    IP4Client *new_client = malloc(sizeof(IP4Client));
    if (!new_client)
        goto ErrorHandler;

    construct_client_tcp_socket(new_client, tcp_sfd, tcp_addr);
    construct_client_udp_address(new_client, server);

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

    if (client->heap_alloc)
        free(client);
}