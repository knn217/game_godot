// Local headers
#include "gui_utils.h"
#include "log/log.hpp"
#include "utils/utils.h"

// Dependencies
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/classes/center_container.hpp>
#include <godot_cpp/classes/scroll_container.hpp>


namespace GUI{
    godot::Node* create_container_vert(godot::Node* parent_node)
    {
        godot::VBoxContainer *v_box_container{nullptr};
        Utils::create_child_node_runtime(parent_node, v_box_container, "VBoxContainer");
        return v_box_container;
    }

    godot::Node* create_container_center(godot::Node* parent_node)
    {
        godot::CenterContainer *center_container{nullptr};
        Utils::create_child_node_runtime(parent_node, center_container, "CenterContainer");
        center_container->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        return center_container;
    }

    godot::Node* create_container_center_vert(godot::Node* parent_node)
    {
        godot::Node *center_container = create_container_center(parent_node);
        godot::Node *v_box_container = create_container_vert(center_container);
        return v_box_container;
    }

    godot::Node* create_container_scroll_vert(godot::Node* parent_node, int vert_size)
    {
        godot::ScrollContainer  *scroll_container{nullptr};
        Utils::create_child_node_runtime(parent_node, scroll_container, "ScrollContainer");
        scroll_container->set_horizontal_scroll_mode(godot::ScrollContainer::SCROLL_MODE_DISABLED);
        scroll_container->set_custom_minimum_size(godot::Vector2(0, vert_size));
        godot::Node *v_box_container = create_container_vert(scroll_container);
        return v_box_container;
    }

    godot::Node* create_container_center_scroll_vert(godot::Node* parent_node)
    {
        godot::Node *center_container = create_container_center(parent_node);
        godot::Node *v_box_container = create_container_scroll_vert(center_container);
        return v_box_container;
    }
}
