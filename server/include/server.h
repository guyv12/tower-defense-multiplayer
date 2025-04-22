#ifndef SERVER_H
#define SERVER_H

#include "socket_util.h"

#include <stdlib.h>
#include <stdbool.h>

#define PORT_NUMBER 2000
#define IP_ANY NULL
#define MAX_CLIENTS 10


//----------------------------- Client Struct --------------------------------

/* Structure to hold the info about the client's connection. When created on the stack manually set the heap_alloc arg to false. */
typedef struct IP4ClientConnection IP4ClientConnection;

struct IP4ClientConnection
{
    int socket_fd;
    struct sockaddr_in address;

    int error;
    bool accepted_successful;

    // to know whether to free the resource or not
    bool heap_alloc;
};


// typedef struct InI6SocketConnection InI6SocketConnection;

// struct InI4SocketConInI6SocketConnectionnection
// {
//     int socket_fd;
//     struct sockaddr_in6 address;

//     int error;
//     bool accepted_successful;
// };


//--------------------------------- Server Struct --------------------------------

typedef struct IP4SocketServer IP4SocketServer;

struct IP4SocketServer
{
    int socket_fd;
    struct sockaddr_in address;

    // perhaps change it to a hashmap some time in the future?
    IP4ClientConnection *client_connections[MAX_CLIENTS];
};


// typedef struct I6SocketServer I6SocketServer;

// struct I6SocketServer
// {
//     int server_socket_fd;
//     struct sockaddr_in6 *address;
// };


//----------------------------- Functions ----------------------------


//---------------------------------- Server Connection ---------------------------------

/* Constructs the socket file descriptor and IPv4 address. */
void init_I4Server(IP4SocketServer *const server);

/* Perform cleanup: close the server socket. */
void free_server_resource(IP4SocketServer *const server);

/* Find a free space in server's client_connections array, and assign the client connection to it.
   Returns 0 on success, returns -1 on failure. */
int add_new_client_connection(IP4ClientConnection *client_connections[], IP4ClientConnection *const client_connection);

/* Find a corresponding entry in server's client_connections array, and assign NULL to it.
   Returns 0 on success, returns -1 on failure. */
int remove_client_connection(IP4ClientConnection *client_connections[], IP4ClientConnection *const client_connection);

/* Bind the server to the created socket, and listen up to connection requests. */
void start_accepting_connections(IP4SocketServer *const server);

void tcp_broadcast();

void udp_broadcast();

/* Send a broadcast message to all the client's sockets. */
void broadcast(const IP4SocketServer *const server, char message[]);


//---------------------------------- Client Connection ---------------------------------

/* Connect a new, dynamic, heap allocated client. User is responsible for freeing allocated struct. */
IP4ClientConnection *accept_incoming_connection_d(IP4SocketServer *const server);

/* Connect static, existing client struct. */
void accept_incoming_connection_s(IP4SocketServer *const server, IP4ClientConnection *const client_connection);

/* Perform cleanup: close the client's socket and if the client's connection struct was heap allocated, free it. */
void free_client_resource(IP4ClientConnection *const client_connection);

/* Create new heap allocated client connection, and delegate a thread to handle it's work. */
int connect_and_execute_d(IP4SocketServer *const server);

/* Modify existing client connection, and delegate a thread to handle it's work. */
int connect_and_execute_s(IP4SocketServer *const server, IP4ClientConnection *const client_connection);

void *client_handler(void *arg);

int recv_print(const int client_socket_fd);

#endif