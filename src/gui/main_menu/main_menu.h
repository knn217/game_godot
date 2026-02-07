#pragma once

// Local headers
#include "connection/lobby.h"

// Dependencies
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/line_edit.hpp>

// C++ standard
#include <vector>

namespace GUI{

enum MenuID : std::uint8_t {
    e_main,
/*  |--*/e_start,
/*       |---*/e_in_game,
/*  |--*/e_online,
/*  |--*/e_settings,
/*       |---*/e_language,
/*       |---*/e_inputs,
/*       |---*/e_audio,
/*  |--*/e_exit,
    e_back,
    //common gui-----------
};

class MainMenu : public godot::Control
{
    GDCLASS(MainMenu, godot::Control);
public:
    MainMenu(){};
    ~MainMenu(){};
    void _ready() override;
    void _process(double p_delta) override;
    void _enter_tree() override;
    void _go_to(std::uint8_t menu_id);
    static void _bind_methods(){};
private:
    void _create_root_menu();
    void _create_back_button();
    void _load_main();
    void _load_start();
    void _load_online();
    void on_join_pressed(Lobby *lobby, LineEdit *ip_input);
    void on_send_pressed(Lobby *lobby, LineEdit *ms_input);
    void _load_settings();
    void _load_language();
    void _load_inputs();
    void _load_lang_file(godot::String const &lang_file_path, godot::String const &mmap_path);
    void _map_input(std::uint8_t const &player_id, std::uint8_t const &input_id);
    void _highlight_button(std::uint8_t const &player_id, std::uint8_t const &input_id, bool const &highlight_on = false);
    void _input_capture();
    void _switch_menu();
    void _reload_menu(){ this->_switch_menu(); } // Calling switch menu will reload the current menu
    void _unload_menu();
    godot::Node *mRootMenu{nullptr}; // For fast unloading of all its children
    std::vector<MenuID> mHistory;
};
}