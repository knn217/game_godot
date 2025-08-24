#pragma once

#include <godot_cpp/classes/node.hpp>

#include "gui/gui.h"
#include "input/input.h"
#include "thread/thread_manager.h"

class App : public godot::Node
{
    GDCLASS(App, godot::Node);
public:
    App(){};
    ~App(){};
    void _notification(int notification);
    void _ready() override;
    void _process(double p_delta) override;
    void _enter_tree() override;
    void _exit_tree() override;
    void _physics_process(double delta) override;
protected:
    void submit_input_window();
    void apply_default_settings();
    static void _bind_methods()
    {
        // signal_binding<App, event::signal_example>::add<double>();
    }
private:
    double mSignalTimer{ 0.0 };
    GUI::Gui* mGui{nullptr};
    RawInputWindow mRawInputWindow;
    ThreadManager mThreadManager;
    // Level* m_active_level{ nullptr };
};
