#pragma once

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/button_group.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>

namespace GUI{

enum MenuID : std::uint8_t {
    e_main,
/*  |--*/e_start,
/*       |---*/e_in_game,
/*  |--*/e_online,
/*  |--*/e_settings,
/*       |---*/e_inputs_p1,
/*       |---*/e_inputs_p2,
/*       |---*/e_inputs_p3,
/*       |---*/e_inputs_p4,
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
    void _switch_menu();
    static void _bind_methods(){}
private:
    void _load_main();
    void _load_settings();
    void _unload_menu();
    godot::Node *mParentMenu{nullptr}; // For fast unloading of all its children
    std::vector<MenuID> mHistory;
};
}