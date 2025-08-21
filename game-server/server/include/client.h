#ifndef CLIENT_H
#define CLIENT_H

#include "socket_util.h"
#include "eventq.h"

#include <stdio.h>
#include <stdbool.h>

//----------------------------- Server Struct --------------------------------

typedef struct IP4Server IP4Server;


//----------------------------- Lobby Struct ---------------------------------

typedef struct IP4Lobby IP4Lobby;


//----------------------------- Client Struct --------------------------------

typedef struct IP4Client IP4Client;

struct IP4Client
{
    /* To act against false packets */
    int32_t id;

    /* TCP Socket File Descriptor */
    int tcp_sfd;
    /* TCP Socket IP Address */
    struct sockaddr_in tcp_addr;

    /* UDP Socket IP Address */
    struct sockaddr_in udp_addr;

    /* Pointer to the client's lobby */
    IP4Lobby *my_lobby;

    /* Flag to signal, that the struct was dynamically allocated */
    bool heap_alloc;
};


//------------------------------- Functions ----------------------------------

void construct_client_tcp_socket(IP4Client *const client, int tcp_sfd, struct sockaddr_in tcp_addr);

void construct_client_udp_address(IP4Client *const client, IP4Lobby *const lobby);

void confirm_tcp_connection(IP4Client *const client);

void confirm_udp_connection(IP4Client *const client);

/* Allocates memory for IP4Client struct, and construct's its fields. */
IP4Client *new_IP4Client(IP4Lobby *const lobby, int tcp_sfd, struct sockaddr_in tcp_addr);

void clear_client(IP4Client *const client);

#endif