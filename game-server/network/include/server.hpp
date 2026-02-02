#pragma once

#ifndef SERVER_HPP
#define SERVER_HPP

#include "tcp_listener.hpp"
#include "client_connection.hpp"
#include "bomberman.pb.h"
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>
#include <queue>

class Server {
public:
    Server(const std::string& ip = "0.0.0.0",
        const uint16_t port = 2000,
        const int max_connections = SOMAXCONN,
        const int player_num = 4);

    ~Server();

    Server& wait_for_players();
    Server& launch_game();

private:
    tcp_listener _listener;
    
    std::vector<client_connection> _clients;
    std::mutex _clients_mutex;
    int _player_num;

    std::thread _game_thread;
    std::atomic<bool> _running;

    std::queue<bomberman::client_input> _in_queue;
    void _client_handler();

    std::queue<bomberman::server_update> _out_queue;
    void _broadcast(google::protobuf::Message& message);
};

#endif // SERVER_HPP