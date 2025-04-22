#include "server.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>


//---------------------------------- Server Connection ---------------------------------

void init_I4Server(IP4SocketServer *const server)
{
	server->socket_fd = create_tcp_ipv4_socket();
	assert(server->socket_fd != -1);

    int result = create_tcp_ipv4_address(&server->address, IP_ANY, PORT_NUMBER);
	assert(result != -1);

	for (int i = 0; i < MAX_CLIENTS; i++)
		server->client_connections[i] = NULL;
}


void free_server_resource(IP4SocketServer *const server)
{
	shutdown(server->socket_fd, SHUT_RDWR);
}


/* Mutex to guard modification of the client_connections on the server */
static pthread_mutex_t client_list_mutex  = PTHREAD_MUTEX_INITIALIZER;
// needs to be global because it's used in every function accessing the client_connections array

int add_new_client_connection(IP4ClientConnection *client_connections[], IP4ClientConnection *const client_connection)
{
	pthread_mutex_lock(&client_list_mutex);

	if (!client_connections || !client_connection || !client_connection->accepted_successful)
		goto ErrorHandler;

	for (int i = 0; i < MAX_CLIENTS; i++)
	{
		if (!client_connections[i])
		{
			client_connections[i] = client_connection;
			pthread_mutex_unlock(&client_list_mutex);
			return 0;
		}
	}

ErrorHandler:	
	// could not find a free spot in the client_connections array
	pthread_mutex_unlock(&client_list_mutex);
	return -1;
}


int remove_client_connection(IP4ClientConnection *client_connections[], IP4ClientConnection *const client_connection)
{
	pthread_mutex_lock(&client_list_mutex);

	if (!client_connections || !client_connection || !client_connection->accepted_successful)
		goto ErrorHandler;

	for (int i = 0; i < MAX_CLIENTS; i++)
	{
		if (client_connections[i] == client_connection)
		{
			client_connections[i] = NULL;
			pthread_mutex_unlock(&client_list_mutex);
			return 0;
		}
	}
	
ErrorHandler:
	// could not find a corresponding client connection in client_connections array
	pthread_mutex_unlock(&client_list_mutex);
	return -1;
}


void start_accepting_connections(IP4SocketServer *const server)
{
	int bind_result = bind(server->socket_fd, (struct sockaddr *)&server->address, sizeof(server->address));
	assert(bind_result != -1);

	int listen_result = listen(server->socket_fd, 10);
	assert(listen_result != -1);
}


void broadcast(const IP4SocketServer *const server, char message[])
{
	pthread_mutex_lock(&client_list_mutex);

	for (int i = 0; i < MAX_CLIENTS; i++)
	{
		/* send the message */
	}

	pthread_mutex_unlock(&client_list_mutex);
}


void tcp_broadcast()
{

}


void udp_broadcast()
{

}


//---------------------------------- Client Connection ---------------------------------

/* Mutex to guard the socket accept connection critical section. */
static pthread_mutex_t accept_connection_mutex = PTHREAD_MUTEX_INITIALIZER;
// needs to be global because it's used in 2 functions, to allow both ways of accepting an incoming connection simultaneously

IP4ClientConnection *accept_incoming_connection_d(IP4SocketServer *const server)
{
	// critical section
	pthread_mutex_lock(&accept_connection_mutex);

	struct sockaddr_in client_addr;

	int client_addr_size = sizeof(struct sockaddr_in);
	int client_socket_fd = accept(server->socket_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_size);
	
	IP4ClientConnection *client_connection = malloc(sizeof(IP4ClientConnection));
	assert(client_connection);

	client_connection->socket_fd = client_socket_fd;
    client_connection->address = client_addr;
	client_connection->accepted_successful = client_socket_fd > 0;

    if (!client_connection->accepted_successful)
		client_connection->error = client_socket_fd;

	// signal to the program to attempt at freeing the pointer
	client_connection->heap_alloc = true;

	add_new_client_connection(server->client_connections, client_connection);

	pthread_mutex_unlock(&accept_connection_mutex);

	return client_connection;
}


void accept_incoming_connection_s(IP4SocketServer *const server, IP4ClientConnection *const client_connection)
{
	// critical section
	pthread_mutex_lock(&accept_connection_mutex);

	struct sockaddr_in client_addr;

	int client_addr_size = sizeof(struct sockaddr_in);
	int client_socket_fd = accept(server->socket_fd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_size);

	client_connection->socket_fd = client_socket_fd;
    client_connection->address = client_addr;
	client_connection->accepted_successful = client_socket_fd > 0;

    if (!client_connection->accepted_successful)
		client_connection->error = client_socket_fd;

	add_new_client_connection(server->client_connections, client_connection);

	pthread_mutex_unlock(&accept_connection_mutex);
}


void free_client_resource(IP4ClientConnection *const client_connection)
{
	// check if the pointer exists
	if (!client_connection)
		return;

	close(client_connection->socket_fd);

	if (client_connection->heap_alloc)
		free(client_connection);
}


int connect_and_execute_d(IP4SocketServer *const server)
{
	IP4ClientConnection *client_connection = accept_incoming_connection_d(server);
	if (!client_connection->accepted_successful)
		goto ErrorHandler;

	pthread_t client_thread;

	int create_thread_result = pthread_create(&client_thread, NULL, client_handler, (void *)client_connection);
	if (create_thread_result != 0)
		goto ErrorHandler;

	pthread_detach(client_thread);

	return 0;

ErrorHandler:

	free_client_resource(client_connection);
	return -1;
}


int connect_and_execute_s(IP4SocketServer *const server, IP4ClientConnection *const client_connection)
{
	accept_incoming_connection_s(server, client_connection);
	if (!client_connection->accepted_successful)
		goto ErrorHandler;

	pthread_t client_thread;

	int create_thread_result = pthread_create(&client_thread, NULL, client_handler, (void *const)client_connection);
	if (create_thread_result != 0)
		goto ErrorHandler;

	pthread_detach(client_thread);

	return 0;

ErrorHandler:

	free_client_resource(client_connection);
	return -1;
}


void *client_handler(void *arg) 
{
	// cast to IP4ClientConnection
	IP4ClientConnection *client_connection = (IP4ClientConnection*)arg;
	printf(">> client thread started for fd: %d\n", client_connection->socket_fd);

	recv_print(client_connection->socket_fd);

	free_client_resource(arg);

	return NULL;
}


int recv_print(const int client_socket_fd)
{
	char buffer[1024] = {};
	while(true)
	{
		ssize_t amount_recieved = recv(client_socket_fd, buffer, 1024, 0);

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
