#pragma once

#include <string>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace Utils{
    template <typename T>
    bool create_child_node(godot::Node *parent_ptr, T *child_ptr, std::string name)
    {
        godot::Engine* engine{ godot::Engine::get_singleton() };
        if (!engine->is_editor_hint() || child_ptr){
            return false;
        }
        child_ptr = memnew(T());
        godot::String child_name{ name.c_str() };
        child_ptr->set_name(child_name);
        parent_ptr->add_child(child_ptr);
        child_ptr->set_owner(parent_ptr);
        godot::UtilityFunctions::print("child_name: ", child_name, "; child: ", child_ptr);
        godot::UtilityFunctions::print("parent_name: ", parent_ptr->get_name(), "; parent: ", parent_ptr);
        return true;
    }
} // End of namespace Utils