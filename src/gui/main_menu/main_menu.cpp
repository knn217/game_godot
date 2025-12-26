#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/button_group.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/grid_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/style_box_flat.hpp>

#include "log/log.hpp"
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
        // Must reload, since there can be more than 1 changed mapping
        SignalManager::_get_singleton().connect(SIGNAL_CONFIG_WAIT_INPUT_DONE, callable_mp(this, &MainMenu::_reload_menu)); // Reload input menu when done
        SignalManager::_get_singleton().connect(SIGNAL_UI_HIGHLIGHT_INPUT, callable_mp(this, &MainMenu::_highlight_button)); // Reload input menu when done
    }

    void MainMenu::_process(double p_delta)
    {
        int fps = godot::Engine::get_singleton()->get_frames_per_second();
        this->mFPSCounter->set_text("FPS: " + godot::String::num_int64(fps));
    }

    void MainMenu::_enter_tree()
    {
        Utils::create_child_node_runtime(this, this->mFPSCounter, "FPSCounter");
        this->mFPSCounter->set_anchors_and_offsets_preset(
            godot::Control::PRESET_BOTTOM_LEFT,
            godot::Control::PRESET_MODE_KEEP_SIZE
        );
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
        DBG_LOG_GODOT("Switching to: ", menu_id);
        this->_unload_menu();
        switch(menu_id)
        {
        case e_main:
            this->_load_main();
            break;
        case e_start:
            this->_load_start();
            break;
        case e_perspective:
        case e_ortho:
        case e_frustum:
            this->_load_in_game();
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
        SignalManager::_get_singleton().emit_signal(SIGNAL_GO_TO_GUI, menu_id);
    }

    void MainMenu::_unload_menu()
    {
        if(!this->mRootMenu){
            return;
        }
        this->mRootMenu->queue_free();
        this->mRootMenu = nullptr;
    }

    void MainMenu::_create_root_menu()
    {
        // Load root menu if not created
        if(!this->mRootMenu){
            Utils::create_child_node_runtime(this, this->mRootMenu, "RootMenu");
        }
    }

    godot::Node* MainMenu::_container_center_vert()
    {
        // Setup centered vertical container
        godot::CenterContainer  *center_container{nullptr};
        godot::VBoxContainer    *v_box_container{nullptr};
        this->_create_root_menu();
        Utils::create_child_node_runtime(this->mRootMenu, center_container, "CenterContainer");
        Utils::create_child_node_runtime(center_container, v_box_container, "VBoxContainer");
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        return v_box_container;
    }

    void MainMenu::_create_back_button()
    {
        // Create back button
        godot::Button *temp_back_button_ptr{nullptr};
        this->_create_root_menu();
        Utils::create_child_node_runtime(this->mRootMenu, temp_back_button_ptr, GUI_BACK);
        temp_back_button_ptr->set_text(GUI_BACK);
        temp_back_button_ptr->set_anchors_and_offsets_preset(
            godot::Control::PRESET_TOP_RIGHT,
            godot::Control::PRESET_MODE_KEEP_SIZE
        );
        // Send signal to Master Gui, which is MainMenu's parent
        temp_back_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(e_back));
    }

    void MainMenu::_load_main()
    {
        // [1] Setup containers for centered vertical buttons
        godot::Node *center_v_container = this->_container_center_vert();

        // [2] Create buttons
        MenuButton buttons[] = {{e_start, GUI_START},
                                {e_settings, GUI_SETTINGS},
                                {e_exit, GUI_EXIT}};
        for (auto button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(center_v_container, temp_button_ptr, button.mText);
            temp_button_ptr->set_text(godot::String(button.mText.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.mMenu));
        }
    }

    void MainMenu::_load_start()
    {
        // [1] Setup containers for centered vertical buttons
        godot::Node *center_v_container = this->_container_center_vert();

        // [2] Create buttons
        MenuButton buttons[] = {{e_perspective, GUI_PERSPECTIVE},
                                {e_ortho, GUI_ORTHO},
                                {e_frustum, GUI_FRUSTUM}};
        for (auto button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(center_v_container, temp_button_ptr, button.mText);
            temp_button_ptr->set_text(godot::String(button.mText.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.mMenu));
        }

        this->_create_back_button();
    }

    void MainMenu::_load_in_game()
    {
        this->_create_back_button();
    }

    void MainMenu::_load_settings()
    {
        // [1] Setup containers for centered vertical buttons
        godot::Node *center_v_container = this->_container_center_vert();

        // [2] Create buttons
        MenuButton buttons[] = {{e_inputs, GUI_INPUTS},
                                {e_audio, GUI_AUDIO}};
        for (auto button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(center_v_container, temp_button_ptr, button.mText);
            temp_button_ptr->set_text(godot::String(button.mText.c_str()));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.mMenu));
        }

        // [2] Create back button
        this->_create_back_button();
    }

    void MainMenu::_load_inputs()
    {
        struct PlayerSlot{
            std::uint8_t mID;
            std::string  mName;
        };
        struct InputButton{
            std::uint8_t mInput;
            std::string  mName;
        };

        // [1] Setup containers for centered horizontal players with inputs
        godot::Node             *center_v_container = this->_container_center_vert();
        godot::GridContainer    *grid_container{nullptr};
        Utils::create_child_node_runtime(center_v_container, grid_container, "GridContainer");
        // grid_container->add_theme_constant_override("separation", 50); // Space the columns out

        // [2] Create players and inputs
        PlayerSlot  players[] ={{e_p1, "Player 1"},
                                {e_p2, "Player 2"}};
        InputButton buttons[] ={{e_control__up, "UP"},
                                {e_control__down, "DOWN"},
                                {e_control__m_up, "MOTION_UP"},
                                {e_control__m_down, "MOTION DOWN"},
                                {e_control__left, "LEFT"},
                                {e_control__right, "RIGHT"},
                                {e_control__m_left, "MOTION LEFT"},
                                {e_control__m_right, "MOTION RIGHT"},
                                {e_control__t_punch, "TRADITION PUNCH"},
                                {e_control__t_kick, "TRADITION KICK"},
                                {e_control__s_punch, "STRONG PUNCH"},
                                {e_control__s_kick, "STRONG KICK"},
                                {e_control__jump, "JUMP"},
                                {e_control__shield, "SHIELD"},
                                {e_control__run, "RUN"}};

        // [2.1] Create label for 1st cell, the label of input column
        godot::Label *input_ptr{nullptr};
        Utils::create_child_node_runtime(grid_container, input_ptr, "input column cell");
        grid_container->set_columns(e_pn + 1);
        input_ptr->set_text(godot::String("INPUT"));
        for (auto player : players){
            // [2.2] Create label for each column (player)
            godot::Label *temp_label_ptr{nullptr};
            Utils::create_child_node_runtime(grid_container, temp_label_ptr, player.mName);
            temp_label_ptr->set_text(godot::String(player.mName.c_str()));
            temp_label_ptr->set_horizontal_alignment(godot::HorizontalAlignment::HORIZONTAL_ALIGNMENT_CENTER);
        }

        // Buttons keep their group's ref so the group will stay alive even when out of scope.
        // The group is freed when all buttons are destroyed
        godot::Ref<godot::ButtonGroup> input_button_group = memnew(godot::ButtonGroup);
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
                InputDevKey input_dev_key{};
                if (input_manager->Ctrl2Input(input_dev_key, player.mID, button.mInput)) {
                    input_kb_raw += godot::OS::get_singleton()->get_keycode_string(input_dev_key.second) + " | ";
                    input_kb_raw += godot::String::num_int64(input_dev_key.first);
                }
                temp_button_ptr->set_toggle_mode(true);
                temp_button_ptr->set_text(input_kb_raw);
                temp_button_ptr->set_button_group(input_button_group); // Button group for single focus
                temp_button_ptr->add_to_group(GROUP_UI_INPUT_BUTTONS); // group for lookup
                temp_button_ptr->set_meta(META_PLAYER_ID, player.mID);   // meta for lookup
                temp_button_ptr->set_meta(META_INPUT_ID, button.mInput); // meta for lookup
                temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_map_input).bind(player.mID, button.mInput));
            }
        }

        // [3] Create back button
        this->_create_back_button();
    }

    void MainMenu::_map_input(std::uint8_t const &player_id, std::uint8_t const &input_id)
    {
        // Set the waiting input
        InputManager::_get_singleton().toggleWaitInput(player_id, input_id);
        DBG_LOG_GODOT("Toggled wait input: ", godot::String::num_int64(player_id), godot::String::num_int64(input_id));
    }

    void MainMenu::_highlight_button(std::uint8_t const &player_id, std::uint8_t const &input_id, bool const &highlight_on)
    {
        godot::TypedArray<godot::Node> input_buttons = this->get_tree()->get_nodes_in_group(GROUP_UI_INPUT_BUTTONS);
        godot::Button *button_ptr{nullptr};
        for (auto const &button : input_buttons){
            godot::Button *temp_ptr = godot::Object::cast_to<godot::Button>(button);
            std::uint8_t player = temp_ptr->get_meta(META_PLAYER_ID, e_pn);
            std::uint8_t input = temp_ptr->get_meta(META_INPUT_ID, e_control__key_n);
            if ((player_id == player) && (input_id == input)){
                button_ptr = godot::Object::cast_to<godot::Button>(button);
                break;
            }
        }

        if (!button_ptr){ return; }
        godot::Color color = godot::Color::from_rgba8(26, 26, 26, 153);
        if (highlight_on){
            switch(player_id)
            {
            case e_p1:
                color = godot::Color(1, 0, 0); // red
                break;
            case e_p2:
                color = godot::Color(0, 0, 1); // blue
                break;
            default:
                break;
            }
        }
        godot::Ref<godot::StyleBoxFlat> style = button_ptr->get_theme_stylebox("normal")->duplicate();
        // DBG_LOG_GODOT("color: ", godot::String::num_int64(style->get_bg_color().get_r8()), godot::String::num_int64(style->get_bg_color().get_g8()), godot::String::num_int64(style->get_bg_color().get_b8()), godot::String::num_int64(style->get_bg_color().get_a8()));
        style->set_bg_color(color);
        button_ptr->add_theme_stylebox_override("normal", style);
        DBG_LOG_GODOT("Highlighted input: ", godot::String::num_int64(player_id), godot::String::num_int64(input_id), godot::String::num_int64(int(highlight_on)));
    }
}