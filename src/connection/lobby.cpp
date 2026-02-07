#include "lobby.h"
#include "log/log.hpp"

#include <godot_cpp/classes/e_net_packet_peer.hpp>

using namespace godot;

void Lobby::_bind_methods()
{
    ClassDB::bind_method(D_METHOD("host_game"), &Lobby::host_game);
    ClassDB::bind_method(D_METHOD("join_game", "address"), &Lobby::join_game);
    
    // Internal callbacks
    ClassDB::bind_method(D_METHOD("_player_connected"), &Lobby::_player_connected);
    ClassDB::bind_method(D_METHOD("_player_disconnected"), &Lobby::_player_disconnected);
    ClassDB::bind_method(D_METHOD("_connected_to_server"), &Lobby::_connected_to_server);
    ClassDB::bind_method(D_METHOD("_connection_failed"), &Lobby::_connection_failed);
    ClassDB::bind_method(D_METHOD("_server_disconnected"), &Lobby::_server_disconnected);
    ClassDB::bind_method(D_METHOD("receive_message", "message"), &Lobby::receive_message);
}

void Lobby::_ready()
{
    // 1. Bind the receiver function

    // 2. Configure the RPC settings for that function
    // RPC_MODE_ANY_PEER: Anyone can call this
    // TRANSFER_MODE_RELIABLE: Guaranteed delivery (good for chat)
    // GDVIRTUAL_BIND(_rpc_config); 
    
    Dictionary config;
    config["rpc_mode"] = MultiplayerAPI::RPC_MODE_ANY_PEER;
    config["transfer_mode"] = MultiplayerPeer::TRANSFER_MODE_RELIABLE; // Reliable UDP is a bit slower but safer, similar to TCP
    
    this->rpc_config("receive_message", config);

    // Dictionary chat_cfg;
    // chat_cfg["rpc_mode"] = MultiplayerAPI::RPC_MODE_ANY_PEER;
    // chat_cfg["transfer_mode"] = MultiplayerPeer::TRANSFER_MODE_RELIABLE;
    // this->rpc_config("receive_chat", chat_cfg);
    
    // Dictionary input_cfg;
    // input_cfg["rpc_mode"] = MultiplayerAPI::RPC_MODE_ANY_PEER;
    // input_cfg["transfer_mode"] = MultiplayerPeer::TRANSFER_MODE_UNRELIABLE;
    // this->rpc_config("receive_input", input_cfg);

}

void Lobby::host_game()
{
    Error err = this->mPeer->create_server(DEFAULT_PORT, MAX_PEERS);
    if (err != OK) {
        DBG_LOG_GODOT("Failed to host: ", err);
        return;
    }

    this->get_multiplayer()->set_multiplayer_peer(this->mPeer);
    
    // Connect signals to handle peer events
    this->get_multiplayer()->connect("peer_connected", Callable(this, "_player_connected"));
    this->get_multiplayer()->connect("peer_disconnected", Callable(this, "_player_disconnected"));

    DBG_LOG_GODOT("Hosting on port ", DEFAULT_PORT);
}

void Lobby::join_game(const String &address)
{
    Error err = this->mPeer->create_client(address, DEFAULT_PORT);
    if (err != OK) {
        DBG_LOG_GODOT("Failed to join: ", err);
        return;
    }

    this->get_multiplayer()->set_multiplayer_peer(this->mPeer);

    // Client-specific connection signals
    this->get_multiplayer()->connect("connected_to_server", Callable(this, "_connected_to_server"));
    this->get_multiplayer()->connect("connection_failed", Callable(this, "_connection_failed"));
    this->get_multiplayer()->connect("server_disconnected", Callable(this, "_server_disconnected"));

    DBG_LOG_GODOT("Joining... ", address);
}

void Lobby::_player_connected(int id)
{
    // DBG_LOG_GODOT("Player connected: ", id);
    // id is the unique network ID of the person who just joined
    DBG_LOG_GODOT("Handshake complete with peer: ", id);

    // If we are the server (ID 1) and someone else joined, start!
    // if (get_multiplayer()->is_server()) {
    //     // Change scene to the Pong arena
    //     get_tree()->change_scene_to_file("res://pong_arena.tscn");
    // }
    // Replicate logic: If 2 players are in, start the game
}

void Lobby::_player_disconnected(int id)
{
    DBG_LOG_GODOT("Player disconnected: ", id);
}

void Lobby::_connected_to_server()
{
    DBG_LOG_GODOT("Successfully connected to server.");
}

void Lobby::_connection_failed()
{
    this->get_multiplayer()->set_multiplayer_peer(nullptr);
    DBG_LOG_GODOT("Connection failed.");
}

void Lobby::_server_disconnected()
{
    DBG_LOG_GODOT("Server disconnected.");
}

// This runs on the RECEIVING machine
void Lobby::receive_message(const String &message)
{
    int sender_id = this->get_multiplayer()->get_remote_sender_id();
    //  Get the specific ENetPacketPeer for the remote client
    Ref<ENetPacketPeer> packet_peer = this->mPeer->get_peer(sender_id);
    if (packet_peer.is_valid()) {
        // Retrieve the RTT statistic
        double rtt = packet_peer->get_statistic(ENetPacketPeer::PEER_ROUND_TRIP_TIME);
        DBG_LOG_GODOT("RTT to peer ", sender_id, ": ", rtt, "ms");
    }
    DBG_LOG_GODOT("Received from peer ", sender_id, ": ", message);

}

// This runs on the SENDING machine
void Lobby::send_chat_message(const String &message)
{
    // This sends the call to everyone else connected
    this->rpc("receive_message", message);
}