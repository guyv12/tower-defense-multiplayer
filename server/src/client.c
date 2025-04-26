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


void construct_client_udp_address(IP4Client *const client, IP4Server *const server)
{
    pthread_mutex_lock(&server->udp_socket_lock);

    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);

    int recv_len = recvfrom(server->udp_sfd, NULL, 0, 0, (struct sockaddr *)&client_addr, &addr_len);
    client->udp_addr = client_addr;

    client->server_udp_sfd = server->udp_sfd;

    pthread_mutex_unlock(&server->udp_socket_lock);
}


void confirm_tcp_connection(IP4Client *const client)
{
    send(client->tcp_sfd, "TCP_OK", 7, 0);
}


void confirm_udp_connection(IP4Client *const client, IP4Server *const server)
{
    /* send confirmation message of establishing UDP connection via TCP? */
    
    // pthread_mutex_lock(&server->udp_socket_lock);

    // ssize_t udp_sent = sendto(server->udp_sfd, "UDP_OK", 7, 0, (struct sockaddr *)&client->udp_addr, sizeof(client->udp_addr));

    // pthread_mutex_unlock(&server->udp_socket_lock);

    send(client->tcp_sfd, "UDP_OK", 7, 0);
}


IP4Client *new_IP4Client(IP4Server *const server, int tcp_sfd, struct sockaddr_in tcp_addr)
{
    IP4Client *new_client = malloc(sizeof(IP4Client));
    if (!new_client)
        goto ErrorHandler;

    new_client->id = rand() % 100;

    construct_client_tcp_socket(new_client, tcp_sfd, tcp_addr);
    confirm_tcp_connection(new_client);

    construct_client_udp_address(new_client, server);
    confirm_udp_connection(new_client, server);

    new_client->event_queue = &server->event_queue;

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