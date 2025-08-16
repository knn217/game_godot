#pragma once

#include <string>
#include <godot_cpp/classes/node.hpp>

namespace Utils{
    template <typename T>
    bool create_child_node(godot::Node *parent_ptr, T *child_ptr, std::string name)
    {
        if (child_ptr){
            return false;
        }
        child_ptr = memnew(T());
        godot::String child_name{ name.c_str() };
        child_ptr->set_name(child_name);
        parent_ptr->add_child(child_ptr);
        child_ptr->set_owner(parent_ptr);
        return true;
    }
} // End of namespace Utils