#include "server.hpp"
#include <print>

Server::Server(const std::string& ip = "0.0.0.0", const uint16_t port, const int max_connections = SOMAXCONN, const int player_num)
    : _listener(ip, port, max_connections), _player_num(player_num) {}

Server::~Server() {

}

Server& Server::wait_for_players() {
    while (_clients.size() < _player_num) {
        try {
            auto new_connection = _listener.accept();

            new_connection.id = static_cast<int>(_clients.size() + 1);
            _clients.push_back(std::move(new_connection));
            
        } catch (const std::exception& exc) {
            std::println(stderr, "Accept error: {}", exc.what());
        }
    }

    return *this;
}

Server& Server::launch_game() {
    return *this;
}