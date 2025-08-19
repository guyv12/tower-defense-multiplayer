#include <stdio.h>
#include "server.h"


int main(int argc, char *argv[])
{
	IP4Server server;

	init_IP4Server(&server);
	accept_connections(&server);

	return 0;
}	