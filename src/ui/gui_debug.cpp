#include "utils/utils.h"
#include "gui_debug.h"

namespace GUI{
    GuiDebug::GuiDebug()
    {
        
    }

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
        this->mDebugStr->set_text(godot::String::num(FPS));
    }

    void GuiDebug::_enter_tree()
    {
        Utils::create_child_node(this, mDebugStr, "DebugStr");
    }

}