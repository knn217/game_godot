#pragma once

#include <string>
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

namespace Utils{
    template <typename T>
    bool create_child_node(godot::Node* const parent_ptr, T* &child_ptr, std::string name)
    {
        /* The owner of a node will save it to a .tscn file,
        if not passed, we will use parent's owner */

        // [1] Check if parent is null, or child already existed
        godot::Engine* engine{ godot::Engine::get_singleton() };
        if ((!parent_ptr) || child_ptr){
            return false;
        }

        // [2] Set parent
        child_ptr = memnew(T());
        godot::String child_name{ name.c_str() };
        child_ptr->set_name(child_name);
        parent_ptr->add_child(child_ptr);

        // [3] End if runtime
        if (!engine->is_editor_hint()){
            godot::UtilityFunctions::print("child_name: ", child_name, "; child: ", child_ptr);
            godot::UtilityFunctions::print("parent_name: ", parent_ptr->get_name());
            return true;
        }

        // [4] Set owner (only in editor for saving to .tscn)
        godot::Node *owner_ptr = parent_ptr->get_tree()->get_edited_scene_root();
        child_ptr->set_owner(owner_ptr);
        godot::UtilityFunctions::print("child_name: ", child_name, "; child: ", child_ptr, "; owner: ", owner_ptr->get_name());
        godot::UtilityFunctions::print("parent_name: ", parent_ptr->get_name());

        return true;
    }
} // End of namespace Utils