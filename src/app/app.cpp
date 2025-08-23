#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "utils/utils.h"
#include "app.h"

void App::_ready()
{
    this->apply_default_settings();
    bool result = this->mInputReader.init();
}

void App::_enter_tree()
{
    // Set name
    this->set_name("App");
    // Create child nodes recusively, they will also be own by App
    Utils::create_child_node_runtime(this, mGui, "Gui");
}

void App::_physics_process(double delta)
{
    
}

void App::apply_default_settings()
{
    godot::DisplayServer* display_server{ godot::DisplayServer::get_singleton() };
    godot::Engine* engine{ godot::Engine::get_singleton() };

    display_server->window_set_flag(godot::DisplayServer::WindowFlags::WINDOW_FLAG_NO_FOCUS, true); // No-focus window will ignore all input, except mouse clicks
    display_server->window_set_vsync_mode(godot::DisplayServer::VSYNC_DISABLED, 0); // disable vsync
    engine->set_max_fps(30);
}
