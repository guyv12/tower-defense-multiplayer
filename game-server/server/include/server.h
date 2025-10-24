#ifndef SERVER_H
#define SERVER_H

#include "socket_util.h"

#include <stdbool.h>

#define PORT_NUMBER 2000
#define LOBBY_COUNT 1

//----------------------------- Client Struct --------------------------------

typedef struct IP4Client IP4Client;


//----------------------------- Lobby Struct ---------------------------------

typedef struct IP4Lobby IP4Lobby;


//----------------------------- Server Struct --------------------------------

typedef struct IP4Server IP4Server;

struct IP4Server
{
    /* Bool to track the server's work */
    bool running;

    /* TCP Socket File Descriptor */
    int tcp_sfd;
    /* TCP Socket IP Address */
    struct sockaddr_in tcp_addr;

    IP4Lobby *lobbies[LOBBY_COUNT];
};


//------------------------------- Functions ----------------------------------

//------ Server Management -----

void construct_server_tcp_socket(IP4Server *const server);

int init_lobbies(IP4Server *const server);

void init_IP4Server(IP4Server *const server);

void clear_lobbies(IP4Server *const server);

void clear_server(IP4Server *const server);


//--------- Server Work --------

void accept_connections(IP4Server *const server);

int accept_and_launch(IP4Server *const server);

// FIXME I AM BEGGING
int init_accepted_connection(IP4Server *const server,  IP4Client **client, int client_sfd, struct sockaddr_in client_addr);

int launch_client_thread(IP4Client *const client);

#endif