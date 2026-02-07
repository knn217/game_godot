// Local headers
#include "main_menu.h"
#include "log/log.hpp"
#include "utils/utils.h"
#include "gui/define.h"
#include "gui/gui_utils.h"
#include "input/input_data.h"
#include "signal/define.h"
#include "signal/signal_manager.h"
#include "input/input_manager.h"
#include "language/language.h"

// Dependencies
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/button_group.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/grid_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/style_box_flat.hpp>

namespace GUI{
    struct MenuButton{
        // This button type is for switching to a different menu
        MenuID          mMenuId;
        LanguageEntry   mTextId;
    };

    void MainMenu::_ready()
    {
        // Must reload, since there can be more than 1 changed mapping
        SNGLTON(SignalManager).connect(SIGNAL_CONFIG_WAIT_INPUT_DONE, callable_mp(this, &MainMenu::_reload_menu)); // Reload input menu when done
        SNGLTON(SignalManager).connect(SIGNAL_UI_HIGHLIGHT_INPUT, callable_mp(this, &MainMenu::_highlight_button)); // Reload input menu when done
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
        case e_online:
            this->_load_online();
            break;
        case e_settings:
            this->_load_settings();
            break;
        case e_language:
            this->_load_language();
            break;
        case e_inputs:
            this->_load_inputs();
            break;
        case e_back:
            break; // Back is handled at _go_to already
        case e_exit:
            this->get_tree()->quit(); // Close the app
            break;
        default:
            this->_create_back_button();
            DBG_LOG_GODOT_UI("Not implemented");
            break;
        }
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
            Utils::create_child_node_runtime(this, this->mRootMenu);
        }
    }

    void MainMenu::_create_back_button()
    {
        // Create back button
        godot::HBoxContainer    *h_box_container{nullptr};
        godot::Button           *temp_back_button_ptr{nullptr};
        this->_create_root_menu();
        Utils::create_child_node_runtime(this->mRootMenu, h_box_container);
        godot::TextureRect* temp_icon_ptr = Utils::add_icon(h_box_container, RESOURCE_BACK_ICON);
        Utils::create_child_node_runtime(h_box_container, temp_back_button_ptr);
        temp_icon_ptr->set_anchors_preset(godot::Control::PRESET_LEFT_WIDE, true);
        temp_back_button_ptr->set_text(GET_LANG_GDSTRING(e_ntry__gui_back));
        h_box_container->set_anchors_and_offsets_preset(
            godot::Control::PRESET_TOP_RIGHT,
            godot::Control::PRESET_MODE_KEEP_SIZE
        );
        // Send signal to Master Gui, which is MainMenu's parent
        temp_back_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(e_back));
    }

    void MainMenu::_load_main()
    {
        // [1] Setup containers for centered vertical buttons
        this->_create_root_menu();
        godot::Node *center_v_container = create_container_center_vert(this->mRootMenu);

        // [2] Create buttons
        MenuButton buttons[] = {{e_start,       e_ntry__gui_start},
                                {e_online,      e_ntry__gui_online},
                                {e_settings,    e_ntry__gui_settings},
                                {e_exit,        e_ntry__gui_exit}};
        for (auto const &button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(center_v_container, temp_button_ptr);
            if (e_settings == button.mMenuId){
                godot::TextureRect* temp_icon_ptr = Utils::add_icon(temp_button_ptr, RESOURCE_GEAR_ICON);
                temp_icon_ptr->set_anchors_preset(godot::Control::PRESET_RIGHT_WIDE, true);
            }
            temp_button_ptr->set_text(GET_LANG_GDSTRING(button.mTextId));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.mMenuId));
        }
    }

    void MainMenu::_load_start()
    {
        this->_create_back_button();
    }

    void MainMenu::_load_online()
    {
        // [1] Setup containers for centered vertical buttons
        this->_create_root_menu();
        godot::Node *center_v_container = create_container_center_vert(this->mRootMenu);
        Lobby *temp_lobby = nullptr;
        Button *host_btn = nullptr;
        Button *join_btn = nullptr;
        Button *send_btn = nullptr;
        LineEdit *ip_input = nullptr;
        LineEdit *ms_input = nullptr;
        Utils::create_child_node_runtime(this->mRootMenu, temp_lobby);
        Utils::create_child_node_runtime(center_v_container, host_btn);
        Utils::create_child_node_runtime(center_v_container, join_btn);
        Utils::create_child_node_runtime(center_v_container, ip_input);
        Utils::create_child_node_runtime(center_v_container, send_btn);
        Utils::create_child_node_runtime(center_v_container, ms_input);
        // 2. Connect UI signals to your C++ methods
        if (host_btn) {
            host_btn->set_text("HOST");
            host_btn->connect("pressed", callable_mp(temp_lobby, &Lobby::host_game));
            // host_btn->connect("pressed", Callable(this, "host_game"));
        }
        if (join_btn) {
            // We use a lambda or a wrapper since join_game needs an argument
            join_btn->set_text("JOIN");
            join_btn->connect("pressed", callable_mp(this, &MainMenu::on_join_pressed).bind(temp_lobby, ip_input));
            // join_btn->connect("pressed", Callable(this, "on_join_pressed"));
        }
        if (send_btn) {
            // We use a lambda or a wrapper since join_game needs an argument
            send_btn->set_text("SEND");
            send_btn->connect("pressed", callable_mp(this, &MainMenu::on_send_pressed).bind(temp_lobby, ms_input));
            // send_btn->connect("pressed", Callable(this, "on_join_pressed"));
        }
        // [2] Create back button
        this->_create_back_button();
    }

    void MainMenu::on_join_pressed(Lobby *lobby, LineEdit *ip_input)
    {
        if (ip_input) {
            String text = ip_input->get_text();
            if (text.is_empty()) { text = "127.0.0.1"; }
            lobby->join_game(text);
        }
    }

    void MainMenu::on_send_pressed(Lobby *lobby, LineEdit *ms_input)
    {
        if (ms_input) {
            String text = ms_input->get_text();
            if (!text.is_empty()) {
                // 2. Call your RPC sender
                lobby->send_chat_message(text);
                
                // 3. Clear the box
                ms_input->clear();
            }
        }
    }

    void MainMenu::_load_settings()
    {
        // [1] Setup containers for centered vertical buttons
        this->_create_root_menu();
        godot::Node *center_v_container = create_container_center_vert(this->mRootMenu);

        // [2] Create buttons
        MenuButton buttons[] = {{e_language,    e_ntry__gui_language},
                                {e_inputs,      e_ntry__gui_inputs},
                                {e_audio,       e_ntry__gui_audio}};
        for (auto const &button : buttons){
            godot::Button *temp_button_ptr{nullptr};
            Utils::create_child_node_runtime(center_v_container, temp_button_ptr);
            if (e_inputs == button.mMenuId){
                godot::TextureRect* temp_icon_ptr = Utils::add_icon(temp_button_ptr, RESOURCE_KEYBOARD_ICON);
                temp_icon_ptr->set_anchors_preset(godot::Control::PRESET_RIGHT_WIDE, true);
            }
            temp_button_ptr->set_text(GET_LANG_GDSTRING(button.mTextId));
            // Send signal to Master Gui, which is MainMenu's parent
            temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_go_to).bind(button.mMenuId));
        }

        // [2] Create back button
        this->_create_back_button();
    }

    void MainMenu::_load_language()
    {
        // [1] Setup containers for centered vertical buttons
        this->_create_root_menu();
        godot::Node *center_scroll_v = create_container_center_scroll_vert(this->mRootMenu);
        FilesVec language_files = Utils::list_dir_files(GLOBALIZE_GD_PATH(PATH__LANGUAGE));
        for (auto const &lang_file : language_files) {
            DBG_LOG_STD_COUT(lang_file << "\n");
            godot::Button *temp_button_ptr{nullptr};
            godot::String lang_name = STR_2_GD(lang_file.stem().string());
            godot::String mmap_path{GLOBALIZE_GD_PATH(PATH__LANGUAGE_OUTPUT_MEM_MAP + lang_name)};
            Utils::create_child_node_runtime(center_scroll_v, temp_button_ptr);
            temp_button_ptr->set_text(lang_name);
            temp_button_ptr->connect("pressed", 
                callable_mp(this, &MainMenu::_load_lang_file).bind(
                    STR_2_GD(lang_file.string()), mmap_path
                )
            );
        }

        // [2] Create back button
        this->_create_back_button();
    }

    void MainMenu::_load_lang_file(godot::String const &lang_file_path, godot::String const &mmap_path)
    {
        SNGLTON(LanguageManager)._lang_try_load(GD_2_STR(lang_file_path), GD_2_STR(mmap_path));
        this->_reload_menu();
    }

    void MainMenu::_load_inputs()
    {
        struct PlayerSlot{
            std::uint8_t    mPlayerId;
            std::string     mPlayerName;
        };
        struct InputButton{
            std::uint8_t    mInputId;
            LanguageEntry   mTextId;
        };

        // [1] Setup containers for centered horizontal players with inputs
        this->_create_root_menu();
        godot::Node             *center_v_container = create_container_center_vert(this->mRootMenu);
        godot::GridContainer    *grid_container{nullptr};
        Utils::create_child_node_runtime(center_v_container, grid_container);
        // grid_container->add_theme_constant_override("separation", 50); // Space the columns out

        // [2] Create players and inputs
        PlayerSlot  players[] ={{e_p1,                  GET_LANG_STRING(e_ntry__player) + " 1"},
                                {e_p2,                  GET_LANG_STRING(e_ntry__player) + " 2"}};
        InputButton buttons[] ={{e_control__up,         e_ntry__control__up},
                                {e_control__down,       e_ntry__control__down},
                                {e_control__m_up,       e_ntry__control__m_up},
                                {e_control__m_down,     e_ntry__control__m_down},
                                {e_control__left,       e_ntry__control__left},
                                {e_control__right,      e_ntry__control__right},
                                {e_control__m_left,     e_ntry__control__m_left},
                                {e_control__m_right,    e_ntry__control__m_right},
                                {e_control__t_punch,    e_ntry__control__t_punch},
                                {e_control__t_kick,     e_ntry__control__t_kick},
                                {e_control__s_punch,    e_ntry__control__s_punch},
                                {e_control__s_kick,     e_ntry__control__s_kick},
                                {e_control__jump,       e_ntry__control__jump},
                                {e_control__shield,     e_ntry__control__shield},
                                {e_control__run,        e_ntry__control__run}};

        // [2.1] Create label for 1st cell, the label of input column
        godot::Label *input_ptr{nullptr};
        Utils::create_child_node_runtime(grid_container, input_ptr);
        grid_container->set_columns(e_pn + 1);
        input_ptr->set_text(godot::String("INPUT"));
        for (auto const &player : players){
            // [2.2] Create label for each column (player)
            godot::Label *temp_label_ptr{nullptr};
            Utils::create_child_node_runtime(grid_container, temp_label_ptr);
            temp_label_ptr->set_text(STR_2_GD(player.mPlayerName));
            temp_label_ptr->set_horizontal_alignment(godot::HorizontalAlignment::HORIZONTAL_ALIGNMENT_CENTER);
        }

        // Buttons keep their group's ref so the group will stay alive even when out of scope.
        // The group is freed when all buttons are destroyed
        godot::Ref<godot::ButtonGroup> input_button_group = memnew(godot::ButtonGroup);
        InputManager* input_manager = SNGLTON_PTR(InputManager);
        for (auto button : buttons){
            // [2.3] Create label for row (button)
            godot::Label *temp_label_ptr{nullptr};
            Utils::create_child_node_runtime(grid_container, temp_label_ptr);
            temp_label_ptr->set_text(GET_LANG_GDSTRING(button.mTextId));

            // [2.4] Create input buttons for each player
            for (auto player : players){
                godot::Button *temp_button_ptr{nullptr};
                Utils::create_child_node_runtime(grid_container, temp_button_ptr);
                godot::String input_kb_raw{""};
                InputDevKey input_dev_key{};
                if (input_manager->Ctrl2Input(input_dev_key, player.mPlayerId, button.mInputId)) {
                    input_kb_raw += godot::OS::get_singleton()->get_keycode_string(input_dev_key.mKeyId) + " | ";
                    input_kb_raw += godot::String::num_int64(input_dev_key.mDevId);
                }
                temp_button_ptr->set_toggle_mode(true);
                temp_button_ptr->set_text(input_kb_raw);
                temp_button_ptr->set_button_group(input_button_group); // Button group for single focus
                temp_button_ptr->add_to_group(GROUP_UI_INPUT_BUTTONS); // group for lookup
                temp_button_ptr->set_meta(META_PLAYER_ID, player.mPlayerId);   // meta for lookup
                temp_button_ptr->set_meta(META_INPUT_ID, button.mInputId); // meta for lookup
                temp_button_ptr->connect("pressed", callable_mp(this, &MainMenu::_map_input).bind(player.mPlayerId, button.mInputId));
            }
        }

        // [3] Create back button
        this->_create_back_button();
    }

    void MainMenu::_map_input(std::uint8_t const &player_id, std::uint8_t const &input_id)
    {
        // Set the waiting input
        SNGLTON(InputManager).toggleWaitInput(player_id, input_id);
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