// Local headers
#include "utils/utils.h"
#include "gui/define.h"
#include "gui/gui.h"

// Dependencies
#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/control.hpp>

namespace GUI{
    void Gui::_ready()
    {
        
    }

    void Gui::_enter_tree()
    {
        Utils::create_child_node_runtime(this, this->mMainMenu, "MainMenu");
        // this->mGuiDebug->hide();
    }

    void Gui::_notification(int notification)
    {
        
    }
}
