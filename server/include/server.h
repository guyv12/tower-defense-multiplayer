#ifndef SERVER_H
#define SERVER_H

#include "socket_util.h"
#include "eventq.h"
#include "game_data.h"

#include <stdbool.h>
#include <pthread.h>

#define PORT_NUMBER 2000
#define MAX_CLIENTS 2

//----------------------------- Client Struct --------------------------------

typedef struct IP4Client IP4Client;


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

    /* UDP Socket File Descriptor */
    int udp_sfd;
    /* UDP Socket IP Address */
    struct sockaddr_in udp_addr;

    IP4Client *clients[MAX_CLIENTS];
    EventQueue event_queue;

    GameData game_data;

    
    pthread_t minor_event_handler;
    pthread_t major_event_handler;

    pthread_mutex_t udp_socket_lock;
    pthread_mutex_t clients_array_lock;
};


//------------------------------- Functions ----------------------------------

void construct_server_tcp_socket(IP4Server *const server);

void construct_server_udp_socket(IP4Server *const server);

void construct_client_array(IP4Server *const server);

void init_IP4Server(IP4Server *const server);

void clear_server(IP4Server *const server);

void accept_connections(IP4Server *const server);

void *handle_minor_events(void *arg);

void *handle_major_events(void *arg);

int add_new_client(IP4Server *const server, IP4Client *const client);

int tcp_broadcast(IP4Server *const server, const char *message);

int udp_broadcast(IP4Server *const server, const char *message);

#endif