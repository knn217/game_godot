#pragma once

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/button_group.hpp>
#include <godot_cpp/classes/button.hpp>

namespace GUI{

enum MenuID : std::uint8_t {
    e_main,
/*  |--*/e_start,
/*       |---*/e_in_game,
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
    void _load_main();
    void _load_settings();
    void _load_inputs();
    void _load_devices(); // devices will always be available
    void _map_device(std::uint8_t virt_device_id, godot::Button *button_ptr);
    void _map_input(std::uint8_t player_id, std::uint8_t virt_input_id, godot::Button *button_ptr);
    void _input_capture();
    void _switch_menu();
    void _reload_menu(){ this->_switch_menu(); } // Calling switch menu will reload the current menu
    void _unload_menu();
    void _unload_devices();
    godot::Node *mParentMenu{nullptr}; // For fast unloading of all its children
    godot::Node *mDevicesMenu{nullptr};
    std::vector<MenuID> mHistory;
};
}