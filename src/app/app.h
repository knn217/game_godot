#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/input_event.hpp>

#include "gui/gui.h"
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
    void _input(const godot::Ref<godot::InputEvent> &event);
    inline void _add_debug_text(godot::String str){ this->mDebugStr += str; }
    inline void _add_debug_line(godot::String str){ this->mDebugStr += "\n" + str; }
    inline void _set_debug_text(godot::String str){ this->mGui->_set_debug_text(str); }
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
    ThreadManager mThreadManager;
    godot::String mDebugStr{""};
    // Level* m_active_level{ nullptr };
};
