#include "server.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>


//---------------------------------- Server Connection ---------------------------------

void init_I4Server(I4SocketServer *server)
{
	server->socket_fd = create_tcp_ipv4_socket();
	assert(server->socket_fd != -1);

    int result = create_tcp_ipv4_address(&server->address, IP_ANY, PORT_NUMBER);
	assert(result != -1);
}


void start_accepting_connections(I4SocketServer *const server)
{
	// bind the server to the created socket, and listen up to connection requests
	int bind_result = bind(server->socket_fd, (struct sockaddr *)&server->address, sizeof(server->address));
	assert(bind_result != -1);

	int listen_result = listen(server->socket_fd, 10);
	assert(listen_result != -1);
}


void free_server_resource(I4SocketServer *server)
{
	shutdown(server->socket_fd, SHUT_RDWR);
}


//---------------------------------- Client Connection ---------------------------------

/* global mutex to guard the socket connection critical section */
pthread_mutex_t accept_connection_mutex = PTHREAD_MUTEX_INITIALIZER;

/* prepare new heap allocated connection user is responsible for freeing allocated struct */
InI4SocketConnection *accept_incoming_connection_h(const int server_socket_fd)
{
	// Critical Section
	pthread_mutex_lock(&accept_connection_mutex);

	struct sockaddr_in client_addr;

	int client_addr_size = sizeof(struct sockaddr_in);
	int client_socket_fd = accept(server_socket_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_size);
	
	InI4SocketConnection *client_connection = malloc(sizeof(InI4SocketConnection));
	assert(client_connection);

	client_connection->socket_fd = client_socket_fd;
    client_connection->address = client_addr;
	client_connection->accepted_successful = client_socket_fd > 0;

    if (!client_connection->accepted_successful)
		client_connection->error = client_socket_fd;

	pthread_mutex_unlock(&accept_connection_mutex);

	return client_connection;
}


/* modify stack allocated socket connection */
void accept_incoming_connection_s(InI4SocketConnection *client_connection, int server_socket_fd)
{
	// Critical Section
	pthread_mutex_lock(&accept_connection_mutex);

	struct sockaddr_in client_addr;

	int client_addr_size = sizeof(struct sockaddr_in);
	int client_socket_fd = accept(server_socket_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_size);

	client_connection->socket_fd = client_socket_fd;
    client_connection->address = client_addr;
	client_connection->accepted_successful = client_socket_fd > 0;

    if (!client_connection->accepted_successful)
		client_connection->error = client_socket_fd;

	pthread_mutex_unlock(&accept_connection_mutex);
}


void connect_and_execute(const int server_socket_fd)
{
	InI4SocketConnection *client_connection = accept_incoming_connection_h(server_socket_fd);
	recv_print(client_connection->socket_fd);
}


int recv_print(const int socket_fd)
{
	char buffer[1024] = {};
	while(true)
	{
		ssize_t amount_recieved = recv(socket_fd, buffer, 1024, 0);

		if (amount_recieved == 0)
			return 0;

		if (amount_recieved >= 1024)
			break;

		buffer[amount_recieved] = '\0';
    	printf("response was : %s", buffer);

	}

	// Error Handling

	return 1;
}


//---------------------------------------- TEST ----------------------------------------

void *thread_function(void *arg) 
{
    pthread_mutex_lock(&accept_connection_mutex);  // Lock the critical section
    printf("Thread %ld: Inside critical section\n", pthread_self());
    sleep(1);  // Simulate work
    printf("Thread %ld: Leaving critical section\n", pthread_self());
    pthread_mutex_unlock(&accept_connection_mutex);  // Unlock the critical section
    return NULL;
}