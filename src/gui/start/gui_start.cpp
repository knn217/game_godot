#include <godot_cpp/classes/button.hpp>

#include "gui/define.h"
#include "utils/utils.h"
#include "gui_start.h"

namespace GUI{
    void GuiStart::_ready()
    {
        
    }

    void GuiStart::_process(double p_delta)
    {
        
    }

    void GuiStart::_enter_tree()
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
            temp_button_ptr->connect("pressed", callable_mp(this, &GuiStart::_on_button_pressed).bind(temp_button_ptr->get_name()));
        }
    }

    void GuiStart::_on_button_pressed(godot::String button_name)
    {
        godot::UtilityFunctions::print("Pressed: ", button_name);
    }

}