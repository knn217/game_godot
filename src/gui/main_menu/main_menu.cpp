#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/grid_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/style_box_flat.hpp>

#include "utils/utils.h"
#include "gui/define.h"
#include "input/input_data.h"
#include "signal/define.h"
#include "signal/signal_manager.h"
#include "input/input_manager.h"
#include "main_menu.h"

namespace GUI{
    struct MenuButton{
        // This button type is for switching to a different menu
        MenuID      mMenu;
        std::string mText;
    };

    void MainMenu::_ready()
    {
        SignalManager::_get_singleton().connect(SIGNAL_CONFIG_WAIT_DEVICE_DONE, callable_mp(this, &MainMenu::_load_devices)); // Reload device menu when done
        SignalManager::_get_singleton().connect(SIGNAL_CONFIG_WAIT_INPUT_DONE, callable_mp(this, &MainMenu::_reload_menu)); // Reload input menu when done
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
        this->_load_devices();
    }

    void MainMenu::_unload_menu()
    {
        if(!this->mParentMenu){
            return;
        }
        this->mParentMenu->queue_free();
        this->mParentMenu = nullptr;
    }

    void MainMenu::_unload_devices()
    {
        if(!this->mDevicesMenu){
            return;
        }
        this->mDevicesMenu->queue_free();
        this->mDevicesMenu = nullptr;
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
        InputPlayer players[] ={{e_p_all, "Single Player"},
                                {e_p1, "Player 1"},
                                {e_p2, "Player 2"}};
        InputButton buttons[] ={{e_input_up, "UP"},
                                {e_input_down, "DOWN"},
                                {e_input_m_up, "MOTION_UP"},
                                {e_input_m_down, "MOTION DOWN"},
                                {e_input_left, "LEFT"},
                                {e_input_right, "RIGHT"},
                                {e_input_m_left, "MOTION LEFT"},
                                {e_input_m_right, "MOTION RIGHT"},
                                {e_input_t_punch, "TRADITION PUNCH"},
                                {e_input_t_kick, "TRADITION KICK"},
                                {e_input_s_punch, "STRONG PUNCH"},
                                {e_input_s_kick, "STRONG KICK"},
                                {e_input_jump, "JUMP"},
                                {e_input_shield, "SHIELD"},
                                {e_input_run, "RUN"}};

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

        InputManager* input_manager = InputManager::_get_singleton_ptr();
        for (auto button : buttons){
            // [2.3] Create label for row (button)
            godot::Label *temp_label_ptr{nullptr};
            Utils::create_child_node_runtime(grid_container, temp_label_ptr, button.mName);
            temp_label_ptr->set_text(godot::String(button.mName.c_str()));

            // [2.4] Create input buttons for each player
            for (auto player : players){
                godot::Button *temp_button_ptr{nullptr};
                Utils::create_child_node_runtime(grid_container, temp_button_ptr, button.mName);
                godot::String input_kb_raw{""};
                if(input_manager){
                    InputVirt input_virtual = input_manager->inputPlay2Virt(player.mID, button.mInput);
                    input_kb_raw += godot::OS::get_singleton()->get_keycode_string(input_virtual.second) + " | ";
                    input_kb_raw += godot::String::num_int64(input_virtual.first); 
                }
                temp_button_ptr->set_toggle_mode(true);
                temp_button_ptr->set_text(godot::String(input_kb_raw));
                temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_map_input).bind(player.mID, button.mInput));
            }
        }

        // [3] Add back button
        godot::Button *temp_button_ptr{nullptr};
        Utils::create_child_node_runtime(v_box_container, temp_button_ptr, GUI_BACK);
        temp_button_ptr->set_text(GUI_BACK);
        // Send signal to Master Gui, which is MainMenu's parent
        temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(e_back));
    }

    void MainMenu::_load_devices()
    {
        struct DeviceButton{
            std::uint8_t mID;
            std::string mName;
            godot::Color  mColor;
            godot::Color  mToggleColor;
        };
        // Unload devices 1st
        this->_unload_devices();

        // Create containers for positioning at bottom
        godot::HBoxContainer *h_box_container_bottom{nullptr};
        Utils::create_child_node_runtime(this, this->mParentMenu, "ParentMenu");
        Utils::create_child_node_runtime(this->mParentMenu, this->mDevicesMenu, "DevicesMenu");
        Utils::create_child_node_runtime(this->mDevicesMenu, h_box_container_bottom, "VBoxContainer");
        // h_box_container_bottom->set_anchors_and_offsets_preset(Control::PRESET_BOTTOM_LEFT, Control::PRESET_MODE_KEEP_SIZE, 20);
        h_box_container_bottom->set_anchor(godot::SIDE_TOP, 0.95, true);
        h_box_container_bottom->set_anchor(godot::SIDE_BOTTOM, ANCHOR_END, true, false);

        DeviceButton device_buttons[] ={{1, "kb 1", godot::Color(0, 0, 0.2), godot::Color(0, 0, 1)},
                                        {2, "kb 2", godot::Color(0.2, 0, 0), godot::Color(1, 0, 0)}};

        // [3] Add device-mappers
        InputManager* input_manager = InputManager::_get_singleton_ptr();
        for (auto device_button : device_buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(h_box_container_bottom, temp_button_ptr, device_button.mName);
            {
                godot::Ref<godot::StyleBoxFlat> style;
                style.instantiate();
                style->set_bg_color(device_button.mColor);
                temp_button_ptr->add_theme_stylebox_override("normal", style);
            }
            {
                godot::Ref<godot::StyleBoxFlat> style;
                style.instantiate();
                style->set_bg_color(device_button.mToggleColor);
                temp_button_ptr->add_theme_stylebox_override("hover", style);
                temp_button_ptr->add_theme_stylebox_override("pressed", style);
            }
            godot::String device_id{""};
            if(input_manager){ device_id = godot::String::num_int64(input_manager->deviceVirt2Phys(device_button.mID)); }
            temp_button_ptr->set_toggle_mode(true);
            temp_button_ptr->set_text(godot::String(device_button.mName.c_str()) + ": " + device_id);
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_map_device).bind(device_button.mID));
        }
    }

    void MainMenu::_map_device(std::uint8_t virt_device_id)
    {
        // Set the waiting device
        InputManager::_get_singleton().toggleWaitDevice(virt_device_id);
        godot::UtilityFunctions::print("Toggled wait device: ", godot::String::num_int64(virt_device_id));
    }

    void MainMenu::_map_input(std::uint8_t player_id, std::uint8_t virt_input_id)
    {
        // Set the waiting device
        InputManager::_get_singleton().toggleWaitInput(player_id, virt_input_id);
        godot::UtilityFunctions::print("Toggled wait input: ", godot::String::num_int64(player_id), godot::String::num_int64(virt_input_id));
    }

}