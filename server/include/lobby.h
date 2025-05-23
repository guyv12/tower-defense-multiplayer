#ifndef LOBBY_H
#define LOBBY_H

#include "socket_util.h"
#include "eventq.h"
#include "game_data.h"

#include <stdbool.h>
#include <pthread.h>

#define MAX_CLIENTS 1

//----------------------------- Client Struct --------------------------------

typedef struct IP4Client IP4Client;


//----------------------------- Server Struct --------------------------------

typedef struct IP4Server IP4Server;


//----------------------------- Lobby Struct ---------------------------------

typedef struct IP4Lobby IP4Lobby;

struct IP4Lobby
{
    /* run condition */
    bool open;

    /* UDP Socket File Descriptor */
    int udp_sfd;
    /* UDP Socket IP Address */
    struct sockaddr_in udp_addr;
    /* UDP socket mutex lock */
    pthread_mutex_t udp_lock;

    /* Boolean, Condition and Lock to keep track if sufficient clients are connected - if the game has started */
    bool lobby_ready;
    pthread_cond_t lobby_created;
    /* Lock to for the entire lobby struct to prevent it from being accessed */
    pthread_mutex_t lobby_lock;

    IP4Client *clients[MAX_CLIENTS];
    uint8_t client_count;
    pthread_mutex_t clients_lock;

    /* Game-related structures */
    EventQueue event_queue;
    GameData game_data;

    /* player initiated events */
    pthread_t event_handler;
    /* internal game events */
    pthread_t gold_handler;
    pthread_t position_handler;
};


//------------------------------- Functions ----------------------------------

//------ Lobby Management ------

void init_clients_array(IP4Lobby *const lobby);

void construct_lobby_udp_socket(IP4Lobby *const lobby, int udp_port_number);

void init_IP4Lobby(IP4Lobby *const lobby, IP4Server *const server, int udp_port_number);

void clear_lobby(IP4Lobby *const lobby);

void launch_lobby(IP4Lobby *const lobby);


//----- Lobby Clients Array ----

/* Adds new client connection to the lobby. Returns 0 on success,
   returns 1 on success, and lobby ready to launch, returns -1 on failure*/
int add_new_client(IP4Lobby *const lobby, IP4Client *const client);

int get_client_index(IP4Lobby *const lobby, int client_id);


//------- Lobby Threads --------

/* handle player initiated events - broadcast over tcp */
void *handle_events(void *arg);

/* each second give 1 gold to each player - sends data over tcp */
void *handle_gold(void *arg);

/* constantly updates the positions of the monsters - broadcast over udp */
void *handle_positions(void *arg);

//------ Lobby Broadcasts ------

int hand_ids(IP4Lobby *const lobby);

int hand_map(IP4Lobby *const lobby);

int tcp_broadcast(IP4Lobby *const lobby, const char *message);

int udp_broadcast(IP4Lobby *const lobby, const char *message);

int send_tcp(IP4Client *client_conn, const char *message);

#endif