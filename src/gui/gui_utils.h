#pragma once

// Dependencies
#include <godot_cpp/classes/node.hpp>

namespace GUI{
    godot::Node* create_container_vert(godot::Node* parent_node);
    godot::Node* create_container_center(godot::Node* parent_node);
    godot::Node* create_container_center_vert(godot::Node* parent_node);
    godot::Node* create_container_scroll_vert(godot::Node* parent_node, int vert_size = 200);
    godot::Node* create_container_center_scroll_vert(godot::Node* parent_node);
}