#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "utils/utils.h"
#include "app.h"

App::App()
{
    
}

void App::_ready()
{
    this->apply_default_settings();
}

void App::_enter_tree()
{
    // Set name
    this->set_name("App");
    // Create child nodes recusively, they will also be own by App
    Utils::create_child_node(this, mGui, "Gui");
}

void App::_physics_process(double delta)
{
    // if (engine::editor_active())
    //     return;
    // m_signal_timer += delta;
    // if (m_signal_timer > 1.0)
    // {
    //     this->emit_signal(event::signal_example, delta);
    //     m_signal_timer -= 1.0;
    // }
}

void App::apply_default_settings()
{
    godot::DisplayServer* display_server{ godot::DisplayServer::get_singleton() };
    godot::Engine* engine{ godot::Engine::get_singleton() };
    // disable vsync
    display_server->window_set_vsync_mode(godot::DisplayServer::VSYNC_DISABLED, 0);
    engine->set_max_fps(60);

    // input::use_accumulated_inputs(false);
    // if (not engine::editor_active())
    //     engine::root_window()->set_size({ 1920, 1080 });
}
