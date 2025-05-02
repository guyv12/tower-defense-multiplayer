#include "server.h"
#include "client.h"
#include "lobby.h"
#include "client_handler.h"

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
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


int init_lobbies(IP4Server *const server)
{
	for (int i = 0; i < LOBBY_COUNT; i++)
	{
		server->lobbies[i] = (IP4Lobby *)malloc(sizeof(IP4Lobby));
		if (!server->lobbies[i])
			goto ErrorHandler;

		init_IP4Lobby(server->lobbies[i], server, PORT_NUMBER + i);
	}

	return 0;

ErrorHandler:
	return -1;
}


void init_IP4Server(IP4Server *const server)
{
	server->running = true;
	
	construct_server_tcp_socket(server);
	init_lobbies(server);
	
	printf("Server created successfully\n");
	return;
	
ErrorHandler:
	perror("Error in init_IP4Server\n");
}


void clear_lobbies(IP4Server *const server)
{
	for (int i = 0; i < LOBBY_COUNT; i++)
	{
		clear_lobby(server->lobbies[i]);
		free(server->lobbies[i]);
	}
}


void clear_server(IP4Server *const server)
{
	clear_lobbies(server);

	shutdown(server->tcp_sfd, SHUT_RDWR);
	close(server->tcp_sfd);
}


//------------------------------------ Server Thread --------------------------------

void accept_connections(IP4Server *const server)
{
	while (server->running)
	{
		int result = accept_and_launch(server);

		if (result != 0)
			goto ErrorHandler;
	}

	clear_server(server);
	return;

ErrorHandler:
	server->running = false;
	clear_server(server);
}


int accept_and_launch(IP4Server *const server)
{
	IP4Client *client;
	struct sockaddr_in client_addr;
	int client_addr_size = sizeof(struct sockaddr_in);

	int client_sfd = accept(server->tcp_sfd, (struct sockaddr *)&client_addr, (socklen_t *)&client_addr_size);
		

	int client_init_result = init_accepted_connection(server, &client, client_sfd, client_addr);
	if (client_init_result != 0)
		goto ErrorHandler;

	int client_launch_result = launch_client_thread(client);
	if (client_launch_result != 0)
		goto ErrorHandler;

	return 0;

ErrorHandler:
	return -1;
}


int init_accepted_connection(IP4Server *const server,  IP4Client **client, int client_sfd, struct sockaddr_in client_addr)
{	
	*client = new_IP4Client(server->lobbies[0], client_sfd, client_addr);
	int add_client_result = add_new_client(server->lobbies[0], *client);
	switch(add_client_result)
	{
		case -1:
			return -1;

		case 0:
			return 0;;

		case 1:
			launch_lobby(server->lobbies[0]);
			return 0;
	}
}


int launch_client_thread(IP4Client *const client)
{
	pthread_t client_thread;
	
	int create_thread_result = pthread_create(&client_thread, NULL, client_handler, (void *)client);
	if (create_thread_result != 0)
		goto ErrorHandler;

	pthread_detach(client_thread);

	return 0;

ErrorHandler:
	return -1;
}
