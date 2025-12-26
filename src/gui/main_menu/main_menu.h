#pragma once

#include <vector>

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/label.hpp>

namespace GUI{

enum MenuID : std::uint8_t {
    e_main,
/*  |--*/e_start,
/*      |--*/e_perspective,
/*      |--*/e_ortho,
/*      |--*/e_frustum,
/*  |--*/e_online,
/*  |--*/e_settings,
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
    godot::Node* _container_center_vert();
    void _create_root_menu();
    void _create_back_button();
    void _load_main();
    void _load_start();
    void _load_in_game();
    void _load_settings();
    void _load_inputs();
    void _map_input(std::uint8_t const &player_id, std::uint8_t const &input_id);
    void _highlight_button(std::uint8_t const &player_id, std::uint8_t const &input_id, bool const &highlight_on = false);
    void _input_capture();
    void _switch_menu();
    void _reload_menu(){ this->_switch_menu(); } // Calling switch menu will reload the current menu
    void _unload_menu();
    godot::Node *mRootMenu{nullptr}; // For fast unloading of all its children
    godot::Label *mFPSCounter{nullptr};
    std::vector<MenuID> mHistory;
};
}