#pragma once

// Local headers
#include "log/log.hpp"
#if defined(_WIN32) || defined(_WIN64)
#include "windows/utils_win.h"
#elif defined(__linux__)
#include "linux/utils_linux.h"
#endif

// Dependencies
#include <godot_cpp/classes/engine.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/scene_tree.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/grid_container.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/resource_loader.hpp>
#include <godot_cpp/classes/texture_rect.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// C++ standard
#include <string>

namespace Utils{
    template <typename T>
    bool create_child_node_runtime(godot::Node* const parent_ptr, T* &child_ptr, std::string name)
    {
        /* The owner of a node will save it to a .tscn file,
        if not passed, we will use parent's owner */
        // [1] Check if in editor, parent is null, or child already existed
        godot::Engine* engine{ godot::Engine::get_singleton() };
        if (engine->is_editor_hint() || (!parent_ptr) || child_ptr){
            return false;
        }
        // [2] Set parent
        child_ptr = memnew(T());
        godot::String child_name{ name.c_str() };
        child_ptr->set_name(child_name);
        parent_ptr->add_child(child_ptr);
        // [3] Set owner (only in editor for saving to .tscn)
        // godot::Node *owner_ptr = parent_ptr->get_tree()->get_edited_scene_root();
        godot::Node *owner_ptr = parent_ptr->get_tree()->get_current_scene();
        child_ptr->set_owner(owner_ptr);
        DBG_LOG_GODOT("child_name: ", child_name, "; child: ", child_ptr);
        DBG_LOG_GODOT("parent_name: ", parent_ptr->get_name(), "; owner: ", owner_ptr->get_name());
        return true;
    }

    inline godot::TextureRect* add_icon(godot::Control* const control_ptr, const godot::String &icon_path)
    {
        godot::TextureRect *temp_icon_ptr{nullptr};
        Utils::create_child_node_runtime(control_ptr, temp_icon_ptr, "gear icon");
        control_ptr->set_clip_contents(false);
        // temp_icon_ptr->set_anchors_and_offsets_preset(layout, godot::Control::PRESET_MODE_KEEP_SIZE);
        godot::Ref<godot::Texture2D> tex = godot::ResourceLoader::get_singleton()->load(icon_path);
        temp_icon_ptr->set_texture(tex);
        temp_icon_ptr->set_stretch_mode(godot::TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
        temp_icon_ptr->set_expand_mode(godot::TextureRect::EXPAND_FIT_WIDTH_PROPORTIONAL);
        temp_icon_ptr->set_mouse_filter(godot::Control::MOUSE_FILTER_IGNORE); // clicks go to Button
        return temp_icon_ptr;
    }

    // Define explicit instantiation for common templated types
    extern template bool create_child_node_runtime<godot::Node>(godot::Node* const parent_ptr, godot::Node* &child_ptr, std::string name);
    extern template bool create_child_node_runtime<godot::Label>(godot::Node* const parent_ptr, godot::Label* &child_ptr, std::string name);
    extern template bool create_child_node_runtime<godot::Button>(godot::Node* const parent_ptr, godot::Button* &child_ptr, std::string name);
    extern template bool create_child_node_runtime<godot::GridContainer>(godot::Node* const parent_ptr, godot::GridContainer* &child_ptr, std::string name);
    extern template bool create_child_node_runtime<godot::VBoxContainer>(godot::Node* const parent_ptr, godot::VBoxContainer* &child_ptr, std::string name);
    extern template bool create_child_node_runtime<godot::HBoxContainer>(godot::Node* const parent_ptr, godot::HBoxContainer* &child_ptr, std::string name);
    extern template bool create_child_node_runtime<godot::CenterContainer>(godot::Node* const parent_ptr, godot::CenterContainer* &child_ptr, std::string name);
} // End of namespace Utils