#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>

#include "gui/define.h"
#include "gui/debug/gui_debug.h"
#include "gui/main_menu/main_menu.h"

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
    inline void _set_debug_text(godot::String str){ this->mGuiDebug->_set_debug_text(str); }
    static void _bind_methods(){}
private:
    GuiDebug *mGuiDebug{nullptr};
    MainMenu *mGuiStart{nullptr};
};
}
