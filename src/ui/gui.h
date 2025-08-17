#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>

#include "gui_debug.h"

namespace GUI{
    class Gui : public godot::CanvasLayer
    {
        GDCLASS(Gui, godot::CanvasLayer);
    public:
        Gui();
        ~Gui() = default;
        void _ready() override;
        void _enter_tree() override;
        void _notification(int notification);
        static void _bind_methods(){}
    private:
        GuiDebug *mGuiDebug{nullptr};
    };
}
