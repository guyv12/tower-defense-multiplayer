#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include "client.h"

void *client_handler(void *arg);

int recv_print(IP4Client *const client);

int submit_events(IP4Client *const client);

#endif