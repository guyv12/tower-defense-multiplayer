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

/* Bind the server to the created socket, and listen up to connection requests. */
void start_accepting_connections(IP4SocketServer *const server);

void tcp_broadcast();

void udp_broadcast();

/* Send a broadcast message to all the client's sockets. */
void broadcast(const IP4SocketServer *const server, char message[]);


//---------------------------------- Client Connection ---------------------------------

/* Initialize new, heap allocated, client connection structure, with given values for socket fd, and address */
IP4ClientConnection *init_new_I4Client(IP4ClientConnection *client_connections[], const int client_socket_fd,
     const struct sockaddr_in client_addr);

/* Initialize existing client connection structure, with given values for socket fd, address, heap allocation */
void init_I4Client(IP4ClientConnection *client_connections[],IP4ClientConnection *const client_connection,
     const int client_socket_fd, const struct sockaddr_in client_addr);

/* Loop of the main thread accepting client's connections */
int accept_connections(IP4SocketServer *const server);

/* Perform cleanup: close the client's socket and if the client's connection struct was heap allocated, free it. */
void free_client_resource(IP4ClientConnection *const client_connection);

/* handle connected client's actions */
void *client_handler(void *arg);

int recv_print(const int client_socket_fd);

#endif