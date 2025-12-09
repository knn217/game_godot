#include <godot_cpp/classes/canvas_layer.hpp>
#include <godot_cpp/classes/control.hpp>

#include "utils/utils.h"
#include "gui/define.h"
#include "gui/gui.h"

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
