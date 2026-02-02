#include "server.hpp"
#include <print>

Server::Server(const std::string& ip, const uint16_t port, const int max_connections, const int player_num)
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

void Server::_client_handler() {
    // receive the data from the client
    // make it into a protobuf message of bomberman client_input type
    // put in the queue
}

void Server::_broadcast(google::protobuf::Message& message) {
    std::vector<char> buffer(message.ByteSizeLong());
    
    if (!message.SerializeToArray(buffer.data(), buffer.size())) {
        std::println(stderr, "Serialization error");
        return;
    }
    std::span<const char> message_span(buffer);

    std::lock_guard<std::mutex> lock(_clients_mutex);
    for (auto& client : _clients) {
        try {
            client.socket.send(message_span);
        } catch (const std::exception& exc) {
            std::println(stderr, "Send error: {}", exc.what());
        }
    }
}