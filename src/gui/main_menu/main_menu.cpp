#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>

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
        this->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        this->_go_to(e_main);
    }

    void MainMenu::_go_to(std::uint8_t menu_id)
    {
        if (e_back == menu_id){ this->mHistory.pop_back(); }
        else{ this->mHistory.push_back(MenuID(menu_id)); }
        this->_switch_menu();
        return;
    }

    void MainMenu::_switch_menu()
    {
        MenuID menu_id = mHistory.back();
        godot::UtilityFunctions::print("Switching to: ", menu_id);
        this->_unload_menu();
        switch(menu_id)
        {
        case e_main:
            this->_load_main();
            break;
        case e_start:
            break;
        case e_settings:
            this->_load_settings();
            break;
        case e_exit:
            this->get_tree()->quit(); // Close the app
            break;
        }
    }

    void MainMenu::_unload_menu()
    {
        if(!this->mParentMenu){
            return;
        }
        this->mParentMenu->queue_free();
        this->mParentMenu = nullptr;
    }

    void MainMenu::_load_main()
    {
        godot::CenterContainer  *center_container{nullptr};
        godot::VBoxContainer    *v_box_container{nullptr};
        Utils::create_child_node_runtime(this, this->mParentMenu, "ParentMenu");
        Utils::create_child_node_runtime(this->mParentMenu, center_container, "CenterContainer");
        Utils::create_child_node_runtime(center_container, v_box_container, "VBoxContainer");
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);

        std::pair<MenuID, std::string> buttons[] = {{e_start, GUI_START}, {e_settings, GUI_SETTINGS}, {e_exit, GUI_EXIT}};
        for (auto button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(v_box_container, temp_button_ptr, button.second);
            temp_button_ptr->set_text(godot::String(button.second.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.first));
        }
    }

    void MainMenu::_load_settings()
    {
        godot::CenterContainer  *center_container{nullptr};
        godot::VBoxContainer    *v_box_container{nullptr};
        Utils::create_child_node_runtime(this, this->mParentMenu, "ParentMenu");
        Utils::create_child_node_runtime(this->mParentMenu, center_container, "CenterContainer");
        Utils::create_child_node_runtime(center_container, v_box_container, "VBoxContainer");
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);

        std::pair<MenuID, std::string> buttons[] = {{e_inputs_p1, GUI_INPUTS_P1}, {e_inputs_p2, GUI_INPUTS_P2},
                                                    {e_inputs_p3, GUI_INPUTS_P3}, {e_inputs_p4, GUI_INPUTS_P4}};
        for (auto button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(v_box_container, temp_button_ptr, button.second);
            temp_button_ptr->set_text(godot::String(button.second.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.first));
        }
    }

}