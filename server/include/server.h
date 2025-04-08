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
typedef struct InI4SocketConnection InI4SocketConnection;

struct InI4SocketConnection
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

typedef struct I4SocketServer I4SocketServer;

struct I4SocketServer
{
    int socket_fd;
    struct sockaddr_in address;

    // perhaps change it to a hashmap some time in the future?
    InI4SocketConnection *client_connections[MAX_CLIENTS];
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
void init_I4Server(I4SocketServer *const server);

/* Perform cleanup: close the server socket. */
void free_server_resource(I4SocketServer *const server);

/* Find a free space in server's client_connections array, and assign the client connection to it.
   Returns 0 on success, returns -1 on failure. */
int add_new_client_connection(InI4SocketConnection *client_connections[], InI4SocketConnection *const client_connection);

/* Find a corresponding entry in server's client_connections array, and assign NULL to it.
   Returns 0 on success, returns -1 on failure. */
int remove_client_connection(InI4SocketConnection *client_connections[], InI4SocketConnection *const client_connection);

/* Bind the server to the created socket, and listen up to connection requests. */
void start_accepting_connections(I4SocketServer *const server);

/* Send a broadcast message to all the client's sockets. */
void broadcast(const I4SocketServer *const server, char message[]);


//---------------------------------- Client Connection ---------------------------------

/* Connect a new, dynamic, heap allocated client. User is responsible for freeing allocated struct. */
InI4SocketConnection *accept_incoming_connection_d(I4SocketServer *const server);

/* Connect static, existing client struct. */
void accept_incoming_connection_s(I4SocketServer *const server, InI4SocketConnection *const client_connection);

/* Perform cleanup: close the client's socket and if the client's connection struct was heap allocated, free it. */
void free_client_resource(InI4SocketConnection *const client_connection);

/* Create new heap allocated client connection, and delegate a thread to handle it's work. */
int connect_and_execute_d(I4SocketServer *const server);

/* Modify existing client connection, and delegate a thread to handle it's work. */
int connect_and_execute_s(I4SocketServer *const server, InI4SocketConnection *const client_connection);

void *client_work(void *arg);

int recv_print(const int client_socket_fd);

#endif