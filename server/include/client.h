#ifndef CLIENT_H
#define CLIENT_H

#include "socket_util.h"
#include "eventq.h"

#include <stdio.h>
#include <stdbool.h>

//----------------------------- Server Struct --------------------------------

typedef struct IP4Server IP4Server;


//----------------------------- Client Struct --------------------------------

typedef struct IP4Client IP4Client;

struct IP4Client
{
    /* To work against false packets */
    int id;

    /* TCP Socket File Descriptor */
    int tcp_sfd;
    /* TCP Socket IP Address */
    struct sockaddr_in tcp_addr;

    /* UDP Socket IP Address */
    struct sockaddr_in udp_addr;

    // to re-think
    int server_udp_sfd;

    /* REFERENCED SERVER'S EVENT QUEUE, USE ONLY EVENTQ FUNCTIONS, DO NOT MODIFY */
    EventQueue *event_queue;

    bool heap_alloc;
};


//------------------------------- Functions ----------------------------------

void construct_client_tcp_socket(IP4Client *const client, int tcp_sfd, struct sockaddr_in tcp_addr);

void construct_client_udp_address(IP4Client *const client, IP4Server *const server);

void confirm_tcp_connection(IP4Client *const client);

void confirm_udp_connection(IP4Client *const client, IP4Server *const server);

IP4Client *new_IP4Client(IP4Server *const server, int tcp_sfd, struct sockaddr_in tcp_addr);

void clear_client(IP4Client *const client);

#endif