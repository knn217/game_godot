#include "utils/utils.h"
#include "gui_debug.h"

namespace GUI{
    void GuiDebug::_ready()
    {
        
    }

    void GuiDebug::_process(double p_delta)
    {
        
    }

    void GuiDebug::_enter_tree()
    {
        Utils::create_child_node_runtime(this, mDebugTxt, "DebugTxt");
        this->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        this->mDebugTxt->set_anchors_and_offsets_preset(
            godot::Control::PRESET_TOP_LEFT,
            godot::Control::PRESET_MODE_KEEP_SIZE,
            0
        );
    }

}