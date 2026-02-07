// Local headers
#include "app.h"
#include "define.h"
#include "log/log.hpp"
#include "signal/define.h"
#include "signal/signal_manager.h"
#include "utils/utils.h"
#include "language/language.h"

// Dependencies
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input_event_key.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// C++ standard
#include <bitset>

void App::_ready()
{
    this->apply_default_settings();
}

void App::_process(double p_delta)
{
    
}

void App::_enter_tree()
{
    // Change dir to current exe's dir
    std::filesystem::path exe_path = Utils::get_exe_dir();
    std::filesystem::current_path(exe_path);
    Utils::set_process_name(APP_NAME);
    DBG_LOG_GODOT("Current dir: ", exe_path.string().c_str());
    // Set name
    this->set_name("App");
    // Setup managers before creating child nodes
    this->mInputManager = new InputManager();
    std::string input_config = GLOBALIZE_GD_PATH(SAVE_JSON__PATH);
    DBG_LOG_GODOT("Loading input config from: ", input_config.c_str());
    this->mInputManager->loadConfig(input_config);
    this->mInputManager->setInputActive(e_p1, true);
    this->mInputManager->setInputActive(e_p2, true);

    // Setup language manager for localization
    this->mLangManager = new LanguageManager();
    // Fisrt thing to do is prepare the default languagepack
    mLangManager->_lang_try_load(GLOBALIZE_GD_PATH(FILE__JSON_LANG_DEFAULT), GLOBALIZE_GD_PATH(FILE__BIN_LANG_DEFAULT));
    DBG_LOG_STD_COUT(mLangManager->_get_entry(e_ntry__gui_online) << "\n");

    // Create child nodes recusively, they will also be own by App
    Utils::create_child_node_runtime(this, mGui);
}

void App::_exit_tree()
{
    std::string input_config = GLOBALIZE_GD_PATH(SAVE_JSON__PATH);
    this->mInputManager->saveConfig(input_config);
}

void App::_notification(int notification)
{
    switch (notification)
    {
    case godot::MainLoop::NOTIFICATION_APPLICATION_FOCUS_IN:
        DBG_LOG_GODOT("Godot gained focus");
        break;
    case godot::MainLoop::NOTIFICATION_APPLICATION_FOCUS_OUT:
        DBG_LOG_GODOT("Godot lost focus");
        break;
    }
}


void App::_physics_process(double delta)
{
    
}

void App::_input(const godot::Ref<godot::InputEvent> &event)
{
    godot::Ref<godot::InputEventKey> key_event = event;
    if (!key_event.is_valid()) {
        return;
    }

    // Skip echo key presses
    if (key_event->is_echo()){
        return;
    }

    // Config input if waiting
    if(this->mInputManager->configInput(key_event->get_device(), key_event->get_keycode())){
        std::string input_config = GLOBALIZE_GD_PATH(SAVE_JSON__PATH);
        this->mInputManager->saveConfig(input_config);
        SNGLTON(SignalManager).emit_signal(SIGNAL_CONFIG_WAIT_INPUT_DONE);
    }

    // Toggle inputs ON/OFF
    if (key_event->is_pressed()){
        this->mInputManager->physInputOn(key_event->get_device(), key_event->get_keycode());
        PlayerControl player_ctrl{};
        if (this->mInputManager->Input2Ctrl(player_ctrl, key_event->get_device(), key_event->get_keycode())) {
            SNGLTON(SignalManager).emit_signal(SIGNAL_UI_HIGHLIGHT_INPUT, player_ctrl.mPlayer, player_ctrl.mControl, true);
        }
    } else if (key_event->is_released()){
        this->mInputManager->physInputOff(key_event->get_device(), key_event->get_keycode());
        PlayerControl player_ctrl{};
        if (this->mInputManager->Input2Ctrl(player_ctrl, key_event->get_device(), key_event->get_keycode())) {
            SNGLTON(SignalManager).emit_signal(SIGNAL_UI_HIGHLIGHT_INPUT, player_ctrl.mPlayer, player_ctrl.mControl, false);
        }
    }

    // Clean up debug text
    mDebugStr = "";

    godot::String key_info = "";
    godot::String key_action = key_event->is_pressed() ? "Pressed" : "Released";
    godot::String key_name = godot::OS::get_singleton()->get_keycode_string(key_event->get_keycode());
    godot::String key_device = godot::String::num_int64(key_event->get_device());
    key_info = key_action + " " + key_name + " " + key_device;
    this->_add_debug_text(key_info);

    // Add inputs to debug text
    for (int i = 0; i < e_pn; i++){
        std::string debug_str{std::to_string(i) + ": "};
        debug_str += std::bitset<16>(mInputManager->getToggleInput(i)).to_string() + " | ";
        debug_str += std::bitset<16>(mInputManager->getSendInput(i).getWhole()).to_string();
        this->_add_debug_line(debug_str.c_str());
    }

    DBG_LOG_GODOT_UI(mDebugStr);
}

void App::apply_default_settings()
{
    godot::DisplayServer* display_server{ godot::DisplayServer::get_singleton() };
    godot::Engine* engine{ godot::Engine::get_singleton() };

    display_server->window_set_vsync_mode(godot::DisplayServer::VSYNC_DISABLED, 0); // disable vsync
    engine->set_max_fps(30);
}

void App::_save_config() {
    // Set some values
    // mConfigFile.set_value("graphics", "fullscreen", true);
    // mConfigFile.set_value("audio", "volume", 0.75);
    // mConfigFile.set_value("player", "name", "Hero");

    // // Save to user://settings.cfg
    // godot::Error err = mConfigFile.save("user://settings.cfg");
    // if (err != godot::OK) {
    //     DBG_LOG_GODOT("Failed to save config file!");
    // } else {
    //     DBG_LOG_GODOT("Config saved.");
    // }
}

void App::_load_config() {
    // godot::Error err = mConfigFile.load("user://settings.cfg");
    // if (err != godot::OK) {
    //     DBG_LOG_GODOT("No config found, using defaults.");
    //     return;
    // }

    // bool fullscreen = (bool)mConfigFile.get_value("graphics", "fullscreen", false);
    // double volume = (double)mConfigFile.get_value("audio", "volume", 1.0);
    // godot::String player_name = (godot::String)mConfigFile.get_value("player", "name", "Default");

    // DBG_LOG_GODOT("Loaded settings: fullscreen=", fullscreen,
    //                         ", volume=", volume,
    //                         ", name=", player_name);
}
