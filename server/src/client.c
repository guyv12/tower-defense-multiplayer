#include "client.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>


void make_connection_ip4()
{
    // creation of a socket file descriptor in IPv4 with TCP protocol used for communication
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    assert(socket_fd > 0);

    // construct the address
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(80);
    inet_pton(AF_INET, "142.250.31.100", &addr.sin_addr.s_addr);

    if(connect(socket_fd, (struct sockaddr *)&addr, sizeof(addr)) == 0 )
        printf("connected\n");

    char *message = "GET \\ HTTP/1.1\r\nHost:google.com\r\n\r\n";

    send(socket_fd, message, strlen(message), 0);

    char buffer[1024];
    recv(socket_fd, buffer, 1024, 0);

    printf("response: %s", buffer);
}


// void make_connection_ip6()
// {
//     int socket_fd = socket(AF_INET6, SOCK_STREAM, 0);
//     assert(socket_fd > 0);

//     struct sockaddr_in6 addr;

//     struct sockaddr_in addr;
//     addr.sin6_family = AF_INET6;
//     addr.sin6_port = 2000;
//     inet_pton(AF_INET, "142.250.31.100", &addr.sin6_addr.__in6_u);

//     connect(socket_fd, &addr, sizeof(addr));
// }