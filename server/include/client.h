#ifndef CLIENT_H
#define CLIENT_H

#include "socket_util.h"

#include <stdio.h>
#include <stdbool.h>

//----------------------------- Server Struct --------------------------------

typedef struct IP4Server IP4Server;


typedef struct IP4Client IP4Client;


//----------------------------- Client Struct --------------------------------

typedef struct IP4Client IP4Client;

struct IP4Client
{
    /* TCP Socket File Descriptor */
    int tcp_sfd;
    /* TCP Socket IP Address */
    struct sockaddr_in tcp_addr;

    /* UDP Socket File Descriptor */
    int udp_sfd;
    /* UDP Socket IP Address */
    struct sockaddr_in udp_addr;

    const IP4Server *my_server;

    bool heap_alloc;
};


//------------------------------- Functions ----------------------------------

IP4Client *new_IP4Client(const IP4Server *const server, int tcp_sfd, struct sockaddr_in tcp_addr);

void clear_client(IP4Client *const client);

#endif