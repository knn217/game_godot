#include "utils/utils.h"
#include "gui_debug.h"

namespace GUI{
    void GuiDebug::_ready()
    {
        
    }

    void GuiDebug::_process(double p_delta)
    {
        godot::Engine* engine{ godot::Engine::get_singleton() };
        if(!this->mDebugStr || engine->is_editor_hint()){
            return;
        }
        double FPS = engine->get_frames_per_second();
        godot::String str = godot::String::num(FPS) + "\nabc";
        this->mDebugStr->set_text(str);
    }

    void GuiDebug::_enter_tree()
    {
        Utils::create_child_node_runtime(this, mDebugStr, "DebugStr");
        this->set_anchors_and_offsets_preset(godot::Control::PRESET_FULL_RECT);
        this->mDebugStr->set_anchors_and_offsets_preset(
            godot::Control::PRESET_TOP_LEFT,
            godot::Control::PRESET_MODE_KEEP_SIZE,
            0
        );
    }

}