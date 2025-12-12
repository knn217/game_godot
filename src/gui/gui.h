#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>

#include "gui/define.h"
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
    static void _bind_methods(){}
private:
    MainMenu *mMainMenu{nullptr};
};
}
