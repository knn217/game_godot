// Local headers
#include "utils/utils.h"
#include "gui/define.h"
#include "gui/gui.h"

// Dependencies
#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/theme.hpp>
#include <godot_cpp/classes/theme_db.hpp>

namespace GUI{
    void Gui::_ready()
    {
        
    }

    void Gui::_enter_tree()
    {
        Utils::create_child_node_runtime(this, this->mMainMenu, "MainMenu");
        // this->mGuiDebug->hide();

        this->_set_theme();
    }

    void Gui::_notification(int notification)
    {
        
    }

    void Gui::_set_theme()
    {
        godot::Ref<godot::Theme> theme = godot::ThemeDB::get_singleton()->get_default_theme();
        theme->set_default_font_size(20);
        // theme->set_font_size("font_size", "Button", 20);
    }
}
