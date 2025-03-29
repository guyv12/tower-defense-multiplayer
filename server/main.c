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

	// stack example
	InI4SocketConnection player1;
	accept_incoming_connection_s(&player1, server.socket_fd);
    recv_print(player1.socket_fd);
	close(player1.socket_fd);

	// heap example
	InI4SocketConnection *player2 = accept_incoming_connection_h(server.socket_fd);
	recv_print(player2->socket_fd);
	close(player2->socket_fd);
	free(player2);

	free_server_resource(&server);
	
	return 0;
}	