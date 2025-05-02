#include "server.h"
#include "client.h"
#include "client_handler.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>


//---------------------------------- Server Connection ---------------------------------

void construct_server_tcp_socket(IP4Server *const server)
{
	server->tcp_sfd = create_tcp_ipv4_socket();
	assert(server->tcp_sfd != -1);

	int result_tcp = create_ipv4_address(&server->tcp_addr, NULL, PORT_NUMBER);
	assert(result_tcp != -1);

	int bind_result_tcp = bind(server->tcp_sfd, (struct sockaddr *)&server->tcp_addr, sizeof(server->tcp_addr));
	assert(bind_result_tcp != -1);

	int listen_result = listen(server->tcp_sfd, MAX_CLIENTS);
	assert(listen_result != -1);
}


void construct_server_udp_socket(IP4Server *const server)
{
	server->udp_sfd = create_udp_ipv4_socket();
	assert(server->udp_sfd != -1);
	
	int result_udp = create_ipv4_address(&server->udp_addr, NULL, PORT_NUMBER);
	assert(result_udp != -1);

	int bind_result_udp = bind(server->udp_sfd, (struct sockaddr *)&server->udp_addr, sizeof(server->udp_addr));
	assert(bind_result_udp != -1);
}


void construct_client_array(IP4Server *const server)
{
	for (int i = 0; i < MAX_CLIENTS; i++)
		server->clients[i] = NULL;
}


//TODO add some error handling
void init_IP4Server(IP4Server *const server)
{
	server->running = true;
	
	construct_server_tcp_socket(server);
	construct_server_udp_socket(server);

	construct_client_array(server);
	init_eventq(&server->event_queue);
	init_game_data(&server->game_data);

	pthread_mutex_init(&server->udp_socket_lock, NULL);
	pthread_mutex_init(&server->clients_array_lock, NULL);

	pthread_create(&server->minor_event_handler, NULL, handle_minor_events, (void *)server);
	pthread_create(&server->major_event_handler, NULL, handle_major_events, (void *)server);

	/* main thread goes to accept and clean */
	accept_connections(server);

	return;


ErrorHandler:
	perror("Error in init_IP4Server\n");
}


void clear_server(IP4Server *const server)
{
	shutdown(server->tcp_sfd, SHUT_RDWR);
	close(server->tcp_sfd);

	shutdown(server->udp_sfd, SHUT_RDWR);
	close(server->udp_sfd);

	// Close all client connections as well
	tcp_broadcast(server, NULL);

	pthread_mutex_destroy(&server->udp_socket_lock);
	pthread_mutex_destroy(&server->clients_array_lock);
}


//------------------------------------ Server Threads ---------------------------------

void accept_connections(IP4Server *const server)
{
	while (server->running)
	{
		struct sockaddr_in client_addr;
		int client_addr_size = sizeof(struct sockaddr_in);
		int client_sfd = accept(server->tcp_sfd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_size);
		
		IP4Client *client = new_IP4Client(server, client_sfd, client_addr);
		add_new_client(server, client);

		pthread_t client_thread;

		int create_thread_result = pthread_create(&client_thread, NULL, client_handler, (void *)client);
		if (create_thread_result != 0)
			goto ErrorHandler;

		pthread_detach(client_thread);
	}

ErrorHandler:
	server->running = false;
	pthread_join(server->minor_event_handler, NULL);
	pthread_join(server->major_event_handler, NULL);
	clear_server(server);
}


void *handle_minor_events(void *arg)
{
	IP4Server *const server = (IP4Server *const)arg;

	while (server->running)
	{
		/* get udp event, process, broadcast */
	}

	return NULL;
}


void *handle_major_events(void *arg)
{
	IP4Server *const server = (IP4Server *const)arg;

	while (server->running)
	{
		while (!empty(&server->event_queue))
		{
			process_event(withdraw(&server->event_queue), &server->game_data);

			char *game_data = serialize_game_data(&server->game_data);
			tcp_broadcast(server, game_data);

			free(game_data);
		}
	}

	return NULL;
}


//-------------------------------- Server Clients Array --------------------------------

int add_new_client(IP4Server *const server, IP4Client *const client)
{
	for (int i = 0; i < MAX_CLIENTS; i++)
	{
		if (!server->clients[i])
		{
			server->clients[i] = client;
			return 0;
		}
	}

ErrorHandler:
	return -1;
}


//---------------------------------- Server Broadcasts ---------------------------------

int tcp_broadcast(IP4Server *const server, const char *message)
{
	if (!message)
		message = "END";
		
	for (int i = 0; i < MAX_CLIENTS; i++)
	{
		if (!server->clients[i])
			continue;

		int sfd = server->clients[i]->tcp_sfd;
		ssize_t amount_sent = send(sfd, message, strlen(message), 0);

		if (amount_sent != strlen(message))
			goto ErrorHandler;
	}

	return 0;

ErrorHandler:
	return -1;
}


int udp_broadcast(IP4Server *const server, const char *message)
{
	pthread_mutex_lock(&server->udp_socket_lock);

	if (!message)
		message = "END";
		
	for (int i = 0; i < MAX_CLIENTS; i++)
	{
		if (!server->clients[i])
			continue;
			
		struct sockaddr_in addr = server->clients[i]->udp_addr;
		ssize_t amount_sent = sendto(server->udp_sfd, message, strlen(message), 0, (struct sockaddr *)&addr, sizeof(addr));

		if (amount_sent != strlen(message))
			goto ErrorHandler;
	}

	pthread_mutex_unlock(&server->udp_socket_lock);
	return 0;

ErrorHandler:
	pthread_mutex_unlock(&server->udp_socket_lock);
	return -1;
}
