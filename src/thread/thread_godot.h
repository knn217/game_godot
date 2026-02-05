#pragma once

// Dependencies
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/thread.hpp>

class ThreadGodot : public godot::Node {
    GDCLASS(ThreadGodot, Node);
private:
    godot::Ref<godot::Thread> worker;
protected:
    static void _bind_methods();
    void _notification(int p_what);
public:
    ThreadGodot();
    ~ThreadGodot();
    void demo_threaded_function();
};
