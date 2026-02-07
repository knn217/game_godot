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
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// C++ standard
#include <vector>
#include <string>
#include <filesystem>

#define REL_2_ABS(relative_path)    std::filesystem::absolute(relative_path).string().c_str()
#define GLOBALIZE_GD_PATH(path)     REL_2_ABS(godot::ProjectSettings::get_singleton()->globalize_path(path).utf8().get_data())
#define CSTR_2_GD(const_char)       godot::String::utf8(const_char)
#define STR_2_GD(string)            CSTR_2_GD(string.c_str())
#define GD_2_CSTR(gd_string)        gd_string.utf8().get_data()
#define GD_2_STR(gd_string)         std::string(GD_2_CSTR(gd_string))

using FilesVec = std::vector<std::filesystem::path>;

namespace Utils{
    template <typename T>
    bool create_child_node_runtime(godot::Node* const parent_ptr, T* &child_ptr, std::string const &child_name = "")
    {
        // The owner of a node will save it to a .tscn file. if not passed, use parent's owner
        // [1] Check if in editor, parent is null, or child already existed
        godot::Engine* engine{ godot::Engine::get_singleton() };
        if (engine->is_editor_hint() || (!parent_ptr) || child_ptr){ return false; }
        // [2] Set parent
        child_ptr = memnew(T());
        parent_ptr->add_child(child_ptr);
        // [3] Set owner (only in editor for saving to .tscn)
        godot::Node *owner_ptr = parent_ptr->get_tree()->get_current_scene();
        child_ptr->set_owner(owner_ptr);
        // [4] Set name (optional)
        if (child_name.size()) { child_ptr->set_name(STR_2_GD(child_name)); }
        return true;
    }

    std::filesystem::path get_exe_dir();
    void set_process_name(const char* name);
    godot::Ref<godot::Texture2D> load_external_texture(std::string const &img_path);
    godot::TextureRect* add_icon(godot::Control* const control_ptr, std::string const &icon_path);
    bool create_parent_path(std::filesystem::path const &file_path);
    FilesVec list_dir_files(std::string const &dir);

    // Define explicit instantiation for common templated types
    extern template bool create_child_node_runtime<godot::Node>(godot::Node* const parent_ptr, godot::Node* &child_ptr, std::string const &name);
    extern template bool create_child_node_runtime<godot::Label>(godot::Node* const parent_ptr, godot::Label* &child_ptr, std::string const &name);
    extern template bool create_child_node_runtime<godot::Button>(godot::Node* const parent_ptr, godot::Button* &child_ptr, std::string const &name);
    extern template bool create_child_node_runtime<godot::GridContainer>(godot::Node* const parent_ptr, godot::GridContainer* &child_ptr, std::string const &name);
    extern template bool create_child_node_runtime<godot::VBoxContainer>(godot::Node* const parent_ptr, godot::VBoxContainer* &child_ptr, std::string const &name);
    extern template bool create_child_node_runtime<godot::HBoxContainer>(godot::Node* const parent_ptr, godot::HBoxContainer* &child_ptr, std::string const &name);
    extern template bool create_child_node_runtime<godot::CenterContainer>(godot::Node* const parent_ptr, godot::CenterContainer* &child_ptr, std::string const &name);
} // End of namespace Utils