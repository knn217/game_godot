#include <godot_cpp/classes/engine.hpp>

#include "utils/utils.h"
#include "app.h"

App::App()
{
    Utils::create_child_node(this, mGui, "Gui");
    // Utils::create_child_node(mGui, mGui->mGuiDebug, "Gui");
}

void App::_ready()
{
    this->apply_default_settings();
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
    godot::Engine* engine{ godot::Engine::get_singleton() };
    engine->set_max_fps(60);
    // input::use_accumulated_inputs(false);
    // if (not engine::editor_active())
    //     engine::root_window()->set_size({ 1920, 1080 });
}
