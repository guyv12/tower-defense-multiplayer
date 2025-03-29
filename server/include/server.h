#ifndef SERVER_H
#define SERVER_H

#include "socket_util.h"

#include <stdlib.h>
#include <stdbool.h>

#define PORT_NUMBER 2000
#define IP_ANY NULL


//--------------------------------- Server Struct --------------------------------

typedef struct I4SocketServer I4SocketServer;

struct I4SocketServer
{
    int socket_fd;
    struct sockaddr_in address;
};


// typedef struct I6SocketServer I6SocketServer;

// struct I6SocketServer
// {
//     int server_socket_fd;
//     struct sockaddr_in6 *address;
// };


//----------------------------- Client Struct --------------------------------

typedef struct InI4SocketConnection InI4SocketConnection;

struct InI4SocketConnection
{
    int socket_fd;
    struct sockaddr_in address;

    int error;
    bool accepted_successful;
};


// typedef struct InI6SocketConnection InI6SocketConnection;

// struct InI4SocketConInI6SocketConnectionnection
// {
//     int socket_fd;
//     struct sockaddr_in6 address;

//     int error;
//     bool accepted_successful;
// };


//----------------------------- Functions ----------------------------


//---------------------------------- Server Connection ---------------------------------

/* constructs the socket file descriptor and IPv4 address */
void init_I4Server(I4SocketServer *server);

/* bind the server to the created socket, and listen up to connection requests */
void start_accepting_connections(I4SocketServer *const server);

/* perform cleanup: close the server socket */
void free_server_resource(I4SocketServer *server);


//---------------------------------- Client Connection ---------------------------------

/* connect a new heap allocated connection user is responsible for freeing allocated struct */
InI4SocketConnection *accept_incoming_connection_h(const int server_socket_fd);

/* connect existing socket connection struct */
void accept_incoming_connection_s(InI4SocketConnection *client_connection, int server_socket_fd);

/* to be divided into 2 functions one that starts the connection and other that works on existing one */
void connect_and_execute(const int server_socket_fd);

int recv_print(const int socket_fd);

void free_client_resource(InI4SocketConnection *client_connection);

#endif