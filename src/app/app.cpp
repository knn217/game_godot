#include <godot_cpp/classes/display_server.hpp>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

#include "utils/utils.h"
#include "input/input.h"
#include "app.h"

void App::_ready()
{
    this->apply_default_settings();
    // godot::DisplayServer* display_server{ godot::DisplayServer::get_singleton() };
    // std::int64_t win_handle = display_server->window_get_native_handle(godot::DisplayServer::HandleType::WINDOW_HANDLE);
    // bool result = this->mRawInputWindow.init();
    // auto wrapper = &RawInputWindow::init;
    // RawInputWindow *ptr = &this->mRawInputWindow;
    // this->mThreadManager.submit(wrapper, ptr);
    this->mRawInputWindow.init();
    this->mRawInputWindow.create_window();
    // this->mThreadManager.poolThreads();
    // this->submit_input_window();
}

void App::submit_input_window()
{
    this->mThreadManager.submit_lambda([&]() {
        this->mRawInputWindow.create_window();
        this->mRawInputWindow.loop();
        this->mRawInputWindow.destroy_window();
    });
}

void App::_process(double p_delta)
{
    this->mRawInputWindow.update();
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
    this->mRawInputWindow.destroy_window();
    // this->mRawInputWindow.signal_done();
    // this->mThreadManager.joinThreads();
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
    // case godot::Control::NOTIFICATION_FOCUS_ENTER:
    //     godot::UtilityFunctions::print("Godot lost focus");
    //     break;
    }
}


void App::_physics_process(double delta)
{
    
}

void App::apply_default_settings()
{
    godot::DisplayServer* display_server{ godot::DisplayServer::get_singleton() };
    godot::Engine* engine{ godot::Engine::get_singleton() };

    // display_server->window_set_flag(godot::DisplayServer::WindowFlags::WINDOW_FLAG_NO_FOCUS, true);
    display_server->window_set_vsync_mode(godot::DisplayServer::VSYNC_DISABLED, 0); // disable vsync
    engine->set_max_fps(30);
}
