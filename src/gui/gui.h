#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>

#include "gui/define.h"
#include "gui/debug/gui_debug.h"
#include "gui/start/gui_start.h"

namespace GUI{
class Gui : public godot::CanvasLayer
{
    GDCLASS(Gui, godot::CanvasLayer);
public:
    Gui(){};
    ~Gui(){};
    void _ready() override;
    void _enter_tree() override;
    void _notification(int notification);
    void _switch_screen(godot::String screen_name);
    static void _bind_methods(){
        ADD_SIGNAL(godot::MethodInfo(GUI_SWITCH_SIGNAL,
            godot::PropertyInfo(godot::Variant::STRING, "arg0")
        ));
    }
private:
    GuiDebug *mGuiDebug{nullptr};
    GuiStart *mGuiStart{nullptr};
};
}
