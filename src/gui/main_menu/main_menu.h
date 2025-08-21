#pragma once

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/button_group.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>

namespace GUI{
class MainMenu : public godot::Control
{
    GDCLASS(MainMenu, godot::Control);
public:
    MainMenu(){};
    ~MainMenu(){};
    void _ready() override;
    void _process(double p_delta) override;
    void _enter_tree() override;
    void _switch_menu(godot::String screen_name);
    static void _bind_methods(){}
private:
    godot::ButtonGroup      *mButtons{nullptr};
    godot::CenterContainer  *mCenterContainer{nullptr};
    godot::VBoxContainer    *mVBoxContainer{nullptr};
};
}