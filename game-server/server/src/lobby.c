#include "lobby.h"
#include "server.h"
#include "client.h"

#include <string.h>
#include <assert.h>
#include <unistd.h>

void init_clients_array(IP4Lobby *const lobby)
{
    for (int i = 0; i < MAX_CLIENTS; i++)
        lobby->clients[i] = NULL;
}


void construct_lobby_udp_socket(IP4Lobby *const lobby, int udp_port_number)
{
	lobby->udp_sfd = create_udp_ipv4_socket();
	assert(lobby->udp_sfd != -1);
	
	int result_udp = create_ipv4_address(&lobby->udp_addr, NULL, udp_port_number);
	assert(result_udp != -1);

	int bind_result_udp = bind(lobby->udp_sfd, (struct sockaddr *)&lobby->udp_addr, sizeof(lobby->udp_addr));
	assert(bind_result_udp != -1);
}


void init_IP4Lobby(IP4Lobby *const lobby, IP4Server *const server, int udp_port_number)
{
    construct_lobby_udp_socket(lobby, udp_port_number);
    pthread_mutex_init(&lobby->udp_lock, NULL);
    
    lobby->lobby_ready = false;
    pthread_cond_init(&lobby->lobby_created, NULL);
    pthread_mutex_init(&lobby->lobby_lock, NULL);

    init_clients_array(lobby);
	lobby->client_count = 0;
    pthread_mutex_init(&lobby->clients_lock, NULL);
    
    init_eventq(&lobby->event_queue);
    //init_game_data(&lobby->game_data, MAX_CLIENTS);

    lobby->open = true;
}


void clear_lobby(IP4Lobby *const lobby)
{
    lobby->open = false;

    pthread_join(lobby->event_handler, NULL);
	pthread_join(lobby->gold_handler, NULL);
    pthread_join(lobby->position_handler, NULL);

    // Close all client connections
	tcp_broadcast(lobby, NULL);
	lobby->client_count = 0;
    pthread_mutex_destroy(&lobby->clients_lock);

    /* clear_eventq */
    /* clear_game_data */

    shutdown(lobby->udp_sfd, SHUT_RDWR);
	close(lobby->udp_sfd);
	pthread_mutex_destroy(&lobby->udp_lock);

	pthread_cond_destroy(&lobby->lobby_created);
	pthread_mutex_destroy(&lobby->lobby_lock);
}


void launch_lobby(IP4Lobby *const lobby)
{
    pthread_create(&lobby->event_handler, NULL, handle_events, (void *)lobby);
	pthread_create(&lobby->gold_handler, NULL, handle_gold, (void *)lobby);
	pthread_create(&lobby->position_handler, NULL, handle_positions, (void *)lobby);

	hand_ids(lobby);
	hand_map(lobby);

	lobby->lobby_ready = true;
	pthread_cond_broadcast(&lobby->lobby_created);

    tcp_broadcast(lobby, "START");
}


void *handle_events(void *arg)
{
	IP4Lobby *const lobby = (IP4Lobby *const)arg;

	while (lobby->open)
	{
		// TODO: change to pthread_cond_t
		while (!empty(&lobby->event_queue))
		{
			Event event = withdraw(&lobby->event_queue);
			char *event_data = process_event(event, lobby->game_data);
			
			tcp_broadcast(lobby, event_data);
		}
	}

	return NULL;
}


void *handle_gold(void *arg)
{
	IP4Lobby *const lobby = (IP4Lobby *const)arg;

	while (lobby->open)
	{
		//update_gold(&lobby->game_data);

		//char *gold_data = serialize_gold_data(&lobby->game_data);
		//tcp_broadcast(lobby, gold_data);

		//free(gold_data);
	}

	return NULL;
}


void *handle_positions(void *arg)
{
	IP4Lobby *const lobby = (IP4Lobby *const)arg;

	while (lobby->open)
	{
		//update_positions(&lobby->game_data);

		//char *game_data = serialize_position_data(&lobby->game_data);
		//udp_broadcast(lobby, game_data);

		//free(game_data);
	}

	return NULL;
}


//-------------------------------- Lobby Clients Array ---------------------------------

int add_new_client(IP4Lobby *const lobby, IP4Client *const client)
{
	pthread_mutex_lock(&lobby->clients_lock);

	for (int i = 0; i < MAX_CLIENTS; i++)
	{
		if (!lobby->clients[i])
		{
			lobby->clients[i] = client;
			lobby->client_count++;
			if (i == MAX_CLIENTS - 1)
			{
				pthread_mutex_unlock(&lobby->clients_lock);
                return 1;
			}

			pthread_mutex_unlock(&lobby->clients_lock);
			return 0;
		}
	}

ErrorHandler:
	pthread_mutex_unlock(&lobby->clients_lock);
	return -1;
}


int get_client_index(IP4Lobby *const lobby, int client_id)
{
	pthread_mutex_lock(&lobby->clients_lock);

	for (int i = 0; i < lobby->client_count; i++)
	{
		if (!lobby->clients[i])
			continue;

		if (lobby->clients[i]->id == client_id)
		{
			pthread_mutex_unlock(&lobby->clients_lock);
			return i;
		}
	}

ErrorHandler:
	pthread_mutex_unlock(&lobby->clients_lock);
	return -1;
}


//---------------------------------- Lobby Broadcasts ----------------------------------

int hand_map(IP4Lobby *const lobby)
{
// 	size_t buffer_size;
// 	char *map_data = serialize_game_map(&lobby->game_data.game_map, &buffer_size);

// 	for (int i = 0; i < lobby->client_count; i++)
// 	{
// 		if (!lobby->clients[i])
// 			continue;

// 		int sfd = lobby->clients[i]->tcp_sfd;
// 		ssize_t amount_sent = send(sfd, map_data, buffer_size, 0);

// 		if (amount_sent != 1)
// 			goto ErrorHandler;
// 	}

// 	free(map_data);
// 	return 0;

// ErrorHandler:
// 	free(map_data);
// 	return -1;
}


int hand_ids(IP4Lobby *const lobby)
{
	//TODO id tagging better?
	int32_t id = 1;

	for (int i = 0; i < lobby->client_count; i++)
	{
		if (!lobby->clients[i])
			continue;

		lobby->clients[i]->id = id++;

		int sfd = lobby->clients[i]->tcp_sfd;
		ssize_t amount_sent = send(sfd, &lobby->clients[i]->id, sizeof(int32_t), 0);

		if (amount_sent != 1)
			goto ErrorHandler;
	}

	return 0;

ErrorHandler:
	return -1;
}


int tcp_broadcast(IP4Lobby *const lobby, const char *message)
{
	if (!message)
		message = "END";
		
	for (int i = 0; i < lobby->client_count; i++)
	{
		if (!lobby->clients[i])
			continue;

		int sfd = lobby->clients[i]->tcp_sfd;
		ssize_t amount_sent = send(sfd, message, strlen(message), 0);

		if (amount_sent != strlen(message))
			goto ErrorHandler;
	}

	return 0;

ErrorHandler:
	return -1;
}


int udp_broadcast(IP4Lobby *const lobby, const char *message)
{
	pthread_mutex_lock(&lobby->udp_lock);

	if (!message)
		goto ErrorHandler;
		
	for (int i = 0; i < lobby->client_count; i++)
	{
		if (!lobby->clients[i])
			continue;
			
		struct sockaddr_in addr = lobby->clients[i]->udp_addr;
		ssize_t amount_sent = sendto(lobby->udp_sfd, message, strlen(message), 0, (struct sockaddr *)&addr, sizeof(addr));

		if (amount_sent != strlen(message))
			goto ErrorHandler;
	}

	pthread_mutex_unlock(&lobby->udp_lock);
	return 0;

ErrorHandler:
	pthread_mutex_unlock(&lobby->udp_lock);
	return -1;
}


int send_tcp(IP4Client *client_conn, const char *message)
{
	if (!message)
		message = "END";

	int sfd = client_conn->tcp_sfd;
	ssize_t amount_sent = send(sfd, message, strlen(message), 0);

	if (amount_sent != strlen(message))
		goto ErrorHandler;

	return 0;

ErrorHandler:
	return -1;
}
