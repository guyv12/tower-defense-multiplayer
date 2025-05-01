#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include "client.h"

void *client_handler(void *arg);

int submit_events(IP4Client *const client);

int recv_print(IP4Client *const client);

#endif