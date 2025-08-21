#include <godot_cpp/classes/button.hpp>

#include "utils/utils.h"
#include "gui/define.h"
#include "main_menu.h"

namespace GUI{
    void MainMenu::_ready()
    {
        
    }

    void MainMenu::_process(double p_delta)
    {
        
    }

    void MainMenu::_enter_tree()
    {
        Utils::create_child_node_runtime(this, mCenterContainer, "CenterContainer");
        Utils::create_child_node_runtime(mCenterContainer, mVBoxContainer, "VBoxContainer");
        this->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        mCenterContainer->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);

        this->mButtons = memnew(godot::ButtonGroup());
        std::string button_names[] = {GUI_START, GUI_SETTINGS, GUI_EXIT};
        for (auto button_name : button_names){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(mVBoxContainer, temp_button_ptr, button_name);
            temp_button_ptr->set_text(godot::String(button_name.c_str()));
            temp_button_ptr->set_button_group(this->mButtons);
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_switch_menu).bind(temp_button_ptr->get_name()));
        }
    }

    void MainMenu::_switch_menu(godot::String screen_name)
    {
        godot::UtilityFunctions::print("Switching to: ", screen_name);
    }

}