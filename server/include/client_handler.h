#ifndef CLIENT_HANDLER_H
#define CLIENT_HANDLER_H

void *client_handler(void *arg);

int recv_print(const int client_tcp_sfd);

#endif