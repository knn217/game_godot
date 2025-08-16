#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/node.hpp>

class App : public godot::Node
{
    GDCLASS(App, godot::Node);
public:
    App();
    ~App() = default;
    void _ready() override;
    void _physics_process(double delta) override;
protected:
    void apply_default_settings();
    static void _bind_methods()
    {
        // signal_binding<App, event::signal_example>::add<double>();
    }
private:
    double m_signal_timer{ 0.0 };
    godot::CanvasLayer* m_canvas_layer{ nullptr };
    // AppDialog* m_App_dialog{ nullptr };
    // Level* m_active_level{ nullptr };
};
