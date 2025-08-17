#include "utils/utils.h"
#include "gui_debug.h"

namespace GUI{
    GuiDebug::GuiDebug()
    {
        
    }

    void GuiDebug::_ready()
    {
        
    }

    void GuiDebug::_enter_tree()
    {
        Utils::create_child_node(this, mDebugStr, "DebugStr");
    }

}