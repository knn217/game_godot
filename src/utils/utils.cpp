// Local headers
#include "utils.h"

namespace Utils{
    template bool create_child_node_runtime<godot::Node>(godot::Node* const parent_ptr, godot::Node* &child_ptr, std::string name);
    template bool create_child_node_runtime<godot::Label>(godot::Node* const parent_ptr, godot::Label* &child_ptr, std::string name);
    template bool create_child_node_runtime<godot::Button>(godot::Node* const parent_ptr, godot::Button* &child_ptr, std::string name);
    template bool create_child_node_runtime<godot::GridContainer>(godot::Node* const parent_ptr, godot::GridContainer* &child_ptr, std::string name);
    template bool create_child_node_runtime<godot::VBoxContainer>(godot::Node* const parent_ptr, godot::VBoxContainer* &child_ptr, std::string name);
    template bool create_child_node_runtime<godot::HBoxContainer>(godot::Node* const parent_ptr, godot::HBoxContainer* &child_ptr, std::string name);
    template bool create_child_node_runtime<godot::CenterContainer>(godot::Node* const parent_ptr, godot::CenterContainer* &child_ptr, std::string name);
} // End of namespace Utils