#include <stdio.h>
#include "server.h"

/* MOVE TO SERVER.C LATER */
#include <unistd.h>
#include <pthread.h>
/* MOVE TO SERVER.C LATER */



int main(int argc, char *argv[])
{
	// stack alloc the server
	I4SocketServer server;
	init_I4Server(&server);

	start_accepting_connections(&server);

	InI4SocketConnection *client_connection = accept_incoming_connection(server.socket_fd);	

    recv_print(client_connection->socket_fd);

	close(client_connection->socket_fd);
	free(client_connection);
	
	free_server_resource(&server);
	
	return 0;
}	