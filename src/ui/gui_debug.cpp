#include "utils/utils.h"
#include "gui_debug.h"

namespace GUI{
    GuiDebug::GuiDebug()
    {
        Utils::create_child_node(this, mDebugStr, "DebugStr");
    }

    void GuiDebug::_ready()
    {
        
    }
}