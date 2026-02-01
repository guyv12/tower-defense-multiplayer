#pragma once

#ifndef SERVER_HPP
#define SERVER_HPP

#include "tcp_listener.hpp"
#include "client_connection.hpp"
// #include "bomberman.pb.h"
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <atomic>
#include <queue>

class Server {
public:
    Server(const std::string& ip = "0.0.0.0",
        const uint16_t port,
        const int max_connections = SOMAXCONN,
        const int player_num);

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

    // std::queue<bomberman::client_input>
    // void _client_handler();
    // void _broadcast();
};

#endif // SERVER_HPP