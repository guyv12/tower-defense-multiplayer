#include <stdio.h>
#include "server.h"


int main(int argc, char *argv[])
{
	// stack alloc the server
	IP4Server server;

	init_IP4Server(&server);
	accept_connections(&server);

	return 0;
}	