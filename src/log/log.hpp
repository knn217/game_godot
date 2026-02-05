#pragma once

#if defined(DEV_ENABLED)
    // #warning "DEV_ENABLED is defined, adding log"
    #define LOG_ENABLED
#elif defined(DEBUG_ENABLED)
    // #warning "DEBUG_ENABLED is defined, adding log"
    #define LOG_ENABLED
#else
    // #warning "No flag for logging defined, this is a RELEASE build"
#endif

#ifdef LOG_ENABLED
    // Dependencies
    #include <godot_cpp/variant/utility_functions.hpp>
    #include <godot_cpp/classes/control.hpp>
    #include <godot_cpp/classes/label.hpp>
    #include <godot_cpp/classes/engine.hpp>
    #include <godot_cpp/classes/scene_tree.hpp>

    // C++ standard
    #include <cstdio>
    #include <format>
    #include <iostream>

    #define DBG_LOG_STD_PRINTF(fmt, ...) \
        std::printf("[DEBUG] " fmt, ##__VA_ARGS__);

    #define DBG_LOG_STD_COUT(...) \
        do { std::cout << "[DEBUG] " << __VA_ARGS__; } while (0)

    #define DBG_LOG_GODOT(fmt, ...) \
        godot::UtilityFunctions::print("[DEBUG] " fmt, ##__VA_ARGS__);

    inline void log(godot::String dbg_str)
    {
        static godot::NodePath debug_path{ "/root/dbg_control/dbg_label" };
        godot::SceneTree *tree = godot::Object::cast_to<godot::SceneTree>(godot::Engine::get_singleton()->get_main_loop());
        godot::Node *current_scene = tree->get_current_scene();
        if (!current_scene->has_node(debug_path)){
            DBG_LOG_GODOT("debug path not found in current scene");
            godot::Control *temp_control_ptr = memnew(godot::Control());
            godot::Label   *temp_label_ptr = memnew(godot::Label());
            temp_control_ptr->set_name("dbg_control");
            temp_label_ptr->set_name("dbg_label");
            current_scene->add_child(temp_control_ptr);
            temp_control_ptr->add_child(temp_label_ptr);
            temp_control_ptr->set_owner(current_scene);
            temp_label_ptr->set_owner(current_scene);
            debug_path = temp_label_ptr->get_path();
            DBG_LOG_GODOT("The path is:", debug_path);
            temp_control_ptr->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        }
        // This is unsafe, but it only exist in debug build, so acceptable
        godot::Label *dbg_label = current_scene->get_node<godot::Label>(debug_path);
        dbg_label->set_text(dbg_str);
        return;
    }
    inline void log(const char* dbg_str) { log(godot::String(dbg_str)); }
    inline void log(std::string dbg_str) { log(dbg_str.c_str()); }

    #define DBG_LOG_GODOT_UI(dbg_str)     log(dbg_str);
#else
    #define EMPTY_FUNCTION_CALL(...) \
        do {} while (0)

    #define DBG_LOG_STD_PRINTF    EMPTY_FUNCTION_CALL
    #define DBG_LOG_STD_COUT      EMPTY_FUNCTION_CALL
    #define DBG_LOG_GODOT         EMPTY_FUNCTION_CALL
    #define DBG_LOG_GODOT_UI      EMPTY_FUNCTION_CALL
#endif
