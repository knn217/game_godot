#pragma once

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>

class SignalManager : public godot::Node {
    GDCLASS(SignalManager, godot::Node);

public:
    SignalManager(){ mSingleton = this; };
    ~SignalManager(){ mSingleton = nullptr; };
    static SignalManager *_get_singleton() { return mSingleton; }

protected:
    static void _bind_methods();
private:
    static inline SignalManager *mSingleton;
};
