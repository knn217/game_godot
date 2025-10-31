#include <bitset>

#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input_event_key.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "signal/define.h"
#include "signal/signal_manager.h"
#include "utils/utils.h"
#include "app.h"

void App::_ready()
{
    this->apply_default_settings();
}

void App::_process(double p_delta)
{
    
}

void App::_enter_tree()
{
    // Set name
    this->set_name("App");
    // Setup managers before creating child nodes
    this->mInputManager = new InputManager();
    this->mInputManager->setInputActive(e_p1, true);
    this->mInputManager->setInputActive(e_p2, true);
    // Create child nodes recusively, they will also be own by App
    Utils::create_child_node_runtime(this, mGui, "Gui");
}

void App::_exit_tree()
{
    
}

void App::_notification(int notification)
{
    switch (notification)
    {
    case godot::MainLoop::NOTIFICATION_APPLICATION_FOCUS_IN:
        godot::UtilityFunctions::print("Godot gained focus");
        break;
    case godot::MainLoop::NOTIFICATION_APPLICATION_FOCUS_OUT:
        godot::UtilityFunctions::print("Godot lost focus");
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

    // Config device if waiting
    if(this->mInputManager->configDevice(key_event->get_device())){
        SignalManager::_get_singleton().emit_signal(SIGNAL_CONFIG_WAIT_DEVICE_DONE);
    }
    // Config input if waiting
    if(this->mInputManager->configInput(key_event->get_device(), key_event->get_keycode())){
        SignalManager::_get_singleton().emit_signal(SIGNAL_CONFIG_WAIT_INPUT_DONE);
    }

    // Toggle inputs ON/OFF
    if (key_event->is_pressed()){
        this->mInputManager->physInputOn(key_event->get_device(), key_event->get_keycode());
    } else {
        this->mInputManager->physInputOff(key_event->get_device(), key_event->get_keycode());
    }

    // Clean up debug text
    mDebugStr = "";

    godot::String key_info = "";
    godot::String key_action = key_event->is_pressed() ? "Pressed" : "Released";
    godot::String key_name = godot::OS::get_singleton()->get_keycode_string(key_event->get_keycode());
    godot::String key_device = godot::String::num_int64(key_event->get_device());
    key_info = key_action + " " + key_name + " " + key_device;
    this->_add_debug_text(key_info);

    this->_add_debug_line(std::to_string(mInputManager->getWaitDevice()).c_str());
    // Add devices to debug text
    for (DeviceVirt i = 0; i <= 2; i++){
        std::string debug_str{std::to_string(i) + ": "};
        debug_str += std::to_string(mInputManager->deviceVirt2Phys(i)) + " | ";
        this->_add_debug_line(debug_str.c_str());
    }
    // Add inputs to debug text
    for (int i = 0; i < e_pn; i++){
        std::string debug_str{std::to_string(i) + ": "};
        debug_str += std::bitset<16>(mInputManager->getToggleInput(i)).to_string() + " | ";
        debug_str += std::bitset<16>(mInputManager->getSendInput(i).getWhole()).to_string();
        this->_add_debug_line(debug_str.c_str());
    }

    this->_set_debug_text(mDebugStr);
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
    //     godot::UtilityFunctions::print("Failed to save config file!");
    // } else {
    //     godot::UtilityFunctions::print("Config saved.");
    // }
}

void App::_load_config() {
    // godot::Error err = mConfigFile.load("user://settings.cfg");
    // if (err != godot::OK) {
    //     godot::UtilityFunctions::print("No config found, using defaults.");
    //     return;
    // }

    // bool fullscreen = (bool)mConfigFile.get_value("graphics", "fullscreen", false);
    // double volume = (double)mConfigFile.get_value("audio", "volume", 1.0);
    // godot::String player_name = (godot::String)mConfigFile.get_value("player", "name", "Default");

    // godot::UtilityFunctions::print("Loaded settings: fullscreen=", fullscreen,
    //                         ", volume=", volume,
    //                         ", name=", player_name);
}
