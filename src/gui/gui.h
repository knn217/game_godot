#pragma once

// Local headers
#include "gui/define.h"
#include "gui/main_menu/main_menu.h"

// Dependencies
#include <godot_cpp/classes/canvas_layer.hpp>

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
    void _set_theme();
    MainMenu *mMainMenu{nullptr};
};
}
