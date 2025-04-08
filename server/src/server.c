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


void free_server_resource(I4SocketServer *server)
{
	shutdown(server->socket_fd, SHUT_RDWR);
}


void start_accepting_connections(I4SocketServer *const server)
{
	int bind_result = bind(server->socket_fd, (struct sockaddr *)&server->address, sizeof(server->address));
	assert(bind_result != -1);

	int listen_result = listen(server->socket_fd, 10);
	assert(listen_result != -1);
}


//---------------------------------- Client Connection ---------------------------------

/* global mutex to guard the socket accept connection critical section */
static pthread_mutex_t accept_connection_mutex = PTHREAD_MUTEX_INITIALIZER;


InI4SocketConnection *accept_incoming_connection_d(const int server_socket_fd)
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

	// signal to the program to attempt at freeing the pointer
	client_connection->heap_alloc = true;

	pthread_mutex_unlock(&accept_connection_mutex);

	return client_connection;
}


void accept_incoming_connection_s(const int server_socket_fd, InI4SocketConnection *client_connection)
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


void free_client_resource(InI4SocketConnection *client_connection)
{
	// check if the pointer exists
	if (!client_connection)
		return;

	close(client_connection->socket_fd);

	if (client_connection->heap_alloc)
		free(client_connection);
}


int connect_and_execute_d(const int server_socket_fd)
{
	InI4SocketConnection *client_connection = accept_incoming_connection_d(server_socket_fd);
	if (!client_connection->accepted_successful)
		goto ErrorHandler;

	pthread_t client_thread;

	int create_thread_result = pthread_create(&client_thread, NULL, client_work, (void *)client_connection);
	if (create_thread_result != 0)
		goto ErrorHandler;

	pthread_detach(client_thread);
	
	return 0;

ErrorHandler:

	free_client_resource(client_connection);
	return -1;
}


int connect_and_execute_s(const int server_socket_fd, InI4SocketConnection *client_connection)
{
	accept_incoming_connection_s(server_socket_fd, client_connection);
	if (!client_connection->accepted_successful)
		goto ErrorHandler;

	pthread_t client_thread;

	int create_thread_result = pthread_create(&client_thread, NULL, client_work, (void *)client_connection);
	if (create_thread_result != 0)
		goto ErrorHandler;

	return 0;

ErrorHandler:

	free_client_resource(client_connection);
	return -1;
}


void *client_work(void *arg) 
{
	// cast to InI4SocketConnection
	InI4SocketConnection *client_connection = (InI4SocketConnection *)arg;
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