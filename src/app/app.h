#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/input_event.hpp>
#include <godot_cpp/classes/config_file.hpp>
#include <godot_cpp/classes/file_access.hpp>

#include "gui/gui.h"
#include "thread/thread_manager.h"
#include "input/input_manager.h"

class App : public godot::Node
{
    GDCLASS(App, godot::Node);
public:
    App(){}
    ~App(){}
    // App(){ mSingleton = this; };
    // ~App(){ mSingleton = nullptr; };
    // static App *_get_singleton() { return mSingleton; }

    void _notification(int notification);
    void _ready() override;
    void _process(double p_delta) override;
    void _enter_tree() override;
    void _exit_tree() override;
    void _physics_process(double delta) override;
    void _input(const godot::Ref<godot::InputEvent> &event);
    void _save_config();
    void _load_config();
    inline void _add_debug_text(godot::String str){ this->mDebugStr += str; }
    inline void _add_debug_line(godot::String str){ this->mDebugStr += "\n" + str; }
    inline void _set_debug_text(godot::String str){ this->mGui->_set_debug_text(str); }
protected:
    void toggleWaitDevice(std::uint8_t virt_device_id){ return this->mInputManager->toggleWaitDevice(virt_device_id); }
    void submit_input_window();
    void apply_default_settings();
    static void _bind_methods()
    {
        // signal_binding<App, event::signal_example>::add<double>();
    }
private:
    // static inline App *mSingleton{nullptr};

    double mSignalTimer{ 0.0 };
    GUI::Gui* mGui{nullptr};
    // ThreadManager mThreadManager;
    InputManager *mInputManager{nullptr};
    godot::String mDebugStr{""};
    // godot::ConfigFile mConfigFile;
    // Level* m_active_level{ nullptr };
};
