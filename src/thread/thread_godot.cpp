// Local headers
#include "thread_godot.h"
#include "log/log.hpp"

// Dependencies
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/os.hpp>
#include <godot_cpp/classes/time.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

using namespace godot;

void ThreadGodot::_bind_methods() {
    ClassDB::bind_method(D_METHOD("threaded_function"), &ThreadGodot::demo_threaded_function);
}

void ThreadGodot::_notification(int p_what) {
    // Prevents this from running in the editor, only during game mode. In Godot 4.3+ use Runtime classes.
    if (Engine::get_singleton()->is_editor_hint()) {
        return;
    }

    switch (p_what) {
        case NOTIFICATION_READY: {
            worker.instantiate();
            worker->start(callable_mp(this, &ThreadGodot::demo_threaded_function), Thread::PRIORITY_NORMAL);
        } break;
        case NOTIFICATION_EXIT_TREE: { // Thread must be disposed (or "joined"), for portability.
            // Wait until it exits.
            if (worker.is_valid()) {
                worker->wait_to_finish();
            }

            worker.unref();
        } break;
    }
}

ThreadGodot::ThreadGodot() {
    // Initialize any variables here.
}

ThreadGodot::~ThreadGodot() {
    // Add your cleanup here.
}

void ThreadGodot::demo_threaded_function() {
    DBG_LOG_GODOT("demo_threaded_function started!");
    int i = 0;
    uint64_t start = Time::get_singleton()->get_ticks_msec();
    while (Time::get_singleton()->get_ticks_msec() - start < 5000) {
        OS::get_singleton()->delay_msec(10);
        i++;
    }

    DBG_LOG_GODOT("demo_threaded_function counted to: ", i, ".");
}