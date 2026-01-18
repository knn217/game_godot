#pragma once

// Local headers
#include "singleton/singleton.h"

// Dependencies
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

class SignalManager : public godot::Node, public Singleton<SignalManager>
{
    GDCLASS(SignalManager, godot::Node);

public:
    SignalManager(){};
    ~SignalManager(){};

protected:
    static void _bind_methods();
};
