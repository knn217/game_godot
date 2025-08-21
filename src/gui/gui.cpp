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
        Utils::create_child_node_runtime(this, mGuiDebug, "Debug");
        Utils::create_child_node_runtime(this, mGuiStart, "Start");
        // this->mGuiDebug->hide();

        this->connect(GUI_SWITCH_SIGNAL, callable_mp(this, &Gui::_switch_screen));
    }

    void Gui::_notification(int notification)
    {
        
    }

    void Gui::_switch_screen(godot::String screen_name)
    {
        godot::UtilityFunctions::print("Switching to: ", screen_name);
    }
}
