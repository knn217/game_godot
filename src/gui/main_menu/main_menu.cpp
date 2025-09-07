#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/grid_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>

#include "utils/utils.h"
#include "gui/define.h"
#include "main_menu.h"

namespace GUI{
    struct MenuButton{
        // This button type is for switching to a different menu
        MenuID      mMenu;
        std::string mText;
    };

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
        MenuID menu_id = this->mHistory.back();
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
        case e_inputs:
            this->_load_inputs();
            break;
        case e_back:
            break; // Back is handled at _go_to already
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
        // [1] Setup containers for centered vertical buttons
        godot::CenterContainer  *center_container{nullptr};
        godot::VBoxContainer    *v_box_container{nullptr};
        Utils::create_child_node_runtime(this, this->mParentMenu, "ParentMenu");
        Utils::create_child_node_runtime(this->mParentMenu, center_container, "CenterContainer");
        Utils::create_child_node_runtime(center_container, v_box_container, "VBoxContainer");
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);

        // [2] Create buttons
        MenuButton buttons[] = {{e_start, GUI_START}, {e_settings, GUI_SETTINGS}, {e_exit, GUI_EXIT}};
        for (auto button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(v_box_container, temp_button_ptr, button.mText);
            temp_button_ptr->set_text(godot::String(button.mText.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.mMenu));
        }
    }

    void MainMenu::_load_settings()
    {
        // [1] Setup containers for centered vertical buttons
        godot::CenterContainer  *center_container{nullptr};
        godot::VBoxContainer    *v_box_container{nullptr};
        Utils::create_child_node_runtime(this, this->mParentMenu, "ParentMenu");
        Utils::create_child_node_runtime(this->mParentMenu, center_container, "CenterContainer");
        Utils::create_child_node_runtime(center_container, v_box_container, "VBoxContainer");
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);

        // [2] Create buttons
        MenuButton buttons[] = {{e_inputs, GUI_INPUTS},
                                {e_audio, GUI_AUDIO},
                                {e_back, GUI_BACK}};
        for (auto button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(v_box_container, temp_button_ptr, button.mText);
            temp_button_ptr->set_text(godot::String(button.mText.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.mMenu));
        }
    }

    void MainMenu::_load_inputs()
    {
        struct InputPlayer{
            std::uint8_t mID;
            std::string  mName;
        };
        struct InputButton{
            std::uint8_t mInput;
            std::string  mName;
        };

        // [1] Setup containers for centered horizontal players with inputs
        godot::CenterContainer  *center_container{nullptr};
        godot::VBoxContainer    *v_box_container{nullptr};
        godot::GridContainer    *grid_container{nullptr};
        Utils::create_child_node_runtime(this, this->mParentMenu, "ParentMenu");
        Utils::create_child_node_runtime(this->mParentMenu, center_container, "CenterContainer");
        Utils::create_child_node_runtime(center_container, v_box_container, "VBoxContainer");
        Utils::create_child_node_runtime(v_box_container, grid_container, "GridContainer");
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        grid_container->set_columns(4);
        // grid_container->add_theme_constant_override("separation", 50); // Space the columns out

        // [2] Create players and inputs
        InputPlayer players[] = {{e_all, "Single Player"},
                                {e_p1, "Player 1"},
                                {e_p2, "Player 2"}};
        InputButton buttons[] = {{e_up, "UP"},
                                {e_down, "DOWN"},
                                {e_left, "LEFT"},
                                {e_right, "RIGHT"},
                                {e_jump, "JUMP"},
                                {e_hand, "HAND"},
                                {e_leg, "LEG"}};

        // [2.1] Create label for 1st cell, the label of input column
        godot::Label *input_ptr{nullptr};
        Utils::create_child_node_runtime(grid_container, input_ptr, "input column cell");
        input_ptr->set_text(godot::String("INPUT"));
        for (auto player : players){
            // [2.2] Create label for each column (player)
            godot::Label *temp_label_ptr{nullptr};
            Utils::create_child_node_runtime(grid_container, temp_label_ptr, player.mName);
            temp_label_ptr->set_text(godot::String(player.mName.c_str()));
            temp_label_ptr->set_horizontal_alignment(godot::HorizontalAlignment::HORIZONTAL_ALIGNMENT_CENTER);
        }
        for (auto button : buttons){
            // [2.3] Create label for row (button)
            godot::Label *temp_label_ptr{nullptr};
            Utils::create_child_node_runtime(grid_container, temp_label_ptr, button.mName);
            temp_label_ptr->set_text(godot::String(button.mName.c_str()));

            // [2.4] Create buttons for each player
            for (auto player : players){
                godot::Button *temp_button_ptr{nullptr};
                Utils::create_child_node_runtime(grid_container, temp_button_ptr, button.mName);
                temp_button_ptr->set_text(godot::String((button.mName).c_str()));
                // Send signal to Master Gui, which is MainMenu's parent
                // temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.first));
            }
        }

        // [3] Add back button
        godot::Button *temp_button_ptr{nullptr};
        Utils::create_child_node_runtime(v_box_container, temp_button_ptr, GUI_BACK);
        temp_button_ptr->set_text(godot::String(GUI_BACK));
        // Send signal to Master Gui, which is MainMenu's parent
        temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(e_back));
    }
}