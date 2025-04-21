#include <stdio.h>
#include "server.h"


int main(int argc, char *argv[])
{
	// stack alloc the server
	IP4SocketServer server;
	init_I4Server(&server);

	start_accepting_connections(&server);

	while(true)
		connect_and_execute_d(server.socket_fd);

	free_server_resource(&server);

	return 0;
}	