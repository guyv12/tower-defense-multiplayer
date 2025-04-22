#include <stdio.h>
#include "server.h"


int main(int argc, char *argv[])
{
	// stack alloc the server
	IP4SocketServer server;
	init_I4Server(&server);

	start_accepting_connections(&server);

	accept_connections(&server);

	return 0;
}	