#pragma once

#include <godot_cpp/classes/multiplayer_api.hpp>
#include <godot_cpp/classes/e_net_multiplayer_peer.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/node.hpp>

using namespace godot;

class Lobby : public Node {
    GDCLASS(Lobby, Node)

private:
    const int DEFAULT_PORT = 8910;
    const int MAX_PEERS = 2;
    Ref<ENetMultiplayerPeer> mPeer;

protected:
    static void _bind_methods();

    void _player_connected(int id);
    void _player_disconnected(int id);
    void _connected_to_server();
    void _connection_failed();
    void _server_disconnected();
    void receive_message(const String &message);

public:
    Lobby(){this->mPeer.instantiate();}
    ~Lobby(){}

    void _ready() override;

    // Ported from GDScript
    void host_game();
    void join_game(const String &address);

    // Network callbacks
    void send_chat_message(const String &message);
};
