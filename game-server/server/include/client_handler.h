#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

#include "lobby.h"

/* Main client thread function. Unpacks the struct, runs the work, frees client's resources. */
void *client_handler(void *arg);

/* Loop receiving events from TCP, and submitting them to the event queue */
int submit_events(IP4Client *const client);

/* Test function - receives data over TCP and prints it in the console */
int recv_print(IP4Client *const client);

#endif