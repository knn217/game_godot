// Local headers
#include "utils.h"

#include <godot_cpp/classes/image.hpp>
#include <godot_cpp/classes/image_texture.hpp>
#include <godot_cpp/classes/project_settings.hpp>
#include <godot_cpp/classes/file_access.hpp>
#include <godot_cpp/variant/string.hpp>

namespace Utils{
    godot::Ref<godot::Texture2D> load_external_texture(std::string const &img_path)
    {
        // [1] Convert path to OS absolute path
        godot::String global_path = godot::ProjectSettings::get_singleton()->globalize_path(godot::String(img_path.c_str()));
        // [2] Load the image
        godot::Ref<godot::Image> img = godot::Image::load_from_file(global_path);
        if (img.is_null()) {
            // This is your "Error" check. If it's null, the load failed.
            DBG_LOG_GODOT("Failed to load image at: ", global_path);
            return nullptr;
        }
        // [3] Create texture
        godot::Ref<godot::ImageTexture> tex = godot::ImageTexture::create_from_image(img);
        return tex;
    }

    godot::TextureRect* add_icon(godot::Control* const control_ptr, std::string const &icon_path)
    {
        godot::Ref<godot::Texture2D> tex = load_external_texture(icon_path);
        if (tex.is_null()) {
            DBG_LOG_GODOT("Failed to load image from: ", icon_path.c_str());
        }
        godot::TextureRect *temp_icon_ptr{nullptr};
        Utils::create_child_node_runtime(control_ptr, temp_icon_ptr);
        control_ptr->set_clip_contents(false);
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