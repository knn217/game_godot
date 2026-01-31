// Local headers
#include "utils.h"

namespace Utils{
    godot::TextureRect* add_icon(godot::Control* const control_ptr, std::string const &icon_path)
    {
        godot::TextureRect *temp_icon_ptr{nullptr};
        Utils::create_child_node_runtime(control_ptr, temp_icon_ptr, "gear icon");
        control_ptr->set_clip_contents(false);
        // temp_icon_ptr->set_anchors_and_offsets_preset(layout, godot::Control::PRESET_MODE_KEEP_SIZE);
        godot::Ref<godot::Texture2D> tex = godot::ResourceLoader::get_singleton()->load(godot::String(icon_path.c_str()));
        temp_icon_ptr->set_texture(tex);
        temp_icon_ptr->set_stretch_mode(godot::TextureRect::STRETCH_KEEP_ASPECT_CENTERED);
        temp_icon_ptr->set_expand_mode(godot::TextureRect::EXPAND_FIT_WIDTH_PROPORTIONAL);
        temp_icon_ptr->set_mouse_filter(godot::Control::MOUSE_FILTER_IGNORE); // clicks go to Button
        return temp_icon_ptr;
    }

    bool create_parent_path(std::filesystem::path const &file_path)
    {
        if (!file_path.has_parent_path()) { return true; }
        std::error_code ec;
        std::filesystem::create_directories(file_path.parent_path(), ec);
        if (ec){
            DBG_LOG_STD_PRINTF("Failed to create directory(%s) with error code(%s)\n", file_path.string().c_str(), ec.message().c_str());
            return false;
        }
        return true;
    }

    FilesVec list_dir_files(std::string const &dir)
    {
        FilesVec result{};
        for (const auto& entry : std::filesystem::directory_iterator(dir)) {
            if (entry.is_regular_file()) {
                result.push_back(entry.path());
            }
        }
        return result;
    }

    template bool create_child_node_runtime<godot::Node>(godot::Node* const parent_ptr, godot::Node* &child_ptr, std::string const &name);
    template bool create_child_node_runtime<godot::Label>(godot::Node* const parent_ptr, godot::Label* &child_ptr, std::string const &name);
    template bool create_child_node_runtime<godot::Button>(godot::Node* const parent_ptr, godot::Button* &child_ptr, std::string const &name);
    template bool create_child_node_runtime<godot::GridContainer>(godot::Node* const parent_ptr, godot::GridContainer* &child_ptr, std::string const &name);
    template bool create_child_node_runtime<godot::VBoxContainer>(godot::Node* const parent_ptr, godot::VBoxContainer* &child_ptr, std::string const &name);
    template bool create_child_node_runtime<godot::HBoxContainer>(godot::Node* const parent_ptr, godot::HBoxContainer* &child_ptr, std::string const &name);
    template bool create_child_node_runtime<godot::CenterContainer>(godot::Node* const parent_ptr, godot::CenterContainer* &child_ptr, std::string const &name);
} // End of namespace Utils