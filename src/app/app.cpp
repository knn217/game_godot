#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/input_event_key.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include <Windows.h>

#include "utils/utils.h"
#include "app.h"

void App::_ready()
{
    this->apply_default_settings();
}

void App::_process(double p_delta)
{
    // Clean up debug text
    // mDebugStr = "";
    // godot::Engine* engine{ godot::Engine::get_singleton() };
    // double FPS = engine->get_frames_per_second();
    // this->_add_debug_text(godot::String::num(FPS));
    // this->_set_debug_text(mDebugStr);
}

void App::_enter_tree()
{
    // Set name
    this->set_name("App");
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

    godot::String key_info = "";
    godot::String key_action = key_event->is_pressed() ? "Pressed" : "Released";
    godot::String key_name = godot::OS::get_singleton()->get_keycode_string(key_event->get_keycode());
    godot::String key_device = godot::String::num_int64(key_event->get_device());
    key_info = key_action + " " + key_name + " " + key_device;
    // Clean up debug text
    mDebugStr = "";

    this->_add_debug_text(key_info);
    this->_set_debug_text(mDebugStr);
}

void App::apply_default_settings()
{
    godot::DisplayServer* display_server{ godot::DisplayServer::get_singleton() };
    godot::Engine* engine{ godot::Engine::get_singleton() };

    display_server->window_set_vsync_mode(godot::DisplayServer::VSYNC_DISABLED, 0); // disable vsync
    engine->set_max_fps(30);
}
