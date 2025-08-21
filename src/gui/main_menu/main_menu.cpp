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
        this->_load_start();
    }

    void MainMenu::_switch_menu(godot::String screen_name)
    {
        godot::UtilityFunctions::print("Switching to: ", screen_name);
        if (GUI_EXIT == screen_name){
            this->_unload_menu();
        }
    }

    void MainMenu::_unload_menu()
    {
        this->mParentMenu->queue_free();
        this->mParentMenu = nullptr;
    }

    void MainMenu::_load_start()
    {
        godot::CenterContainer  *center_container{nullptr};
        godot::VBoxContainer    *v_box_container{nullptr};
        Utils::create_child_node_runtime(this, this->mParentMenu, "ParentMenu");
        Utils::create_child_node_runtime(this->mParentMenu, center_container, "CenterContainer");
        Utils::create_child_node_runtime(center_container, v_box_container, "VBoxContainer");
        this->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);

        std::string button_names[] = {GUI_START, GUI_SETTINGS, GUI_EXIT};
        for (auto button_name : button_names){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(v_box_container, temp_button_ptr, button_name);
            temp_button_ptr->set_text(godot::String(button_name.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_switch_menu).bind(temp_button_ptr->get_name()));
        }
    }

}