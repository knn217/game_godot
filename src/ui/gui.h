#pragma once

#include <godot_cpp/classes/canvas_layer.hpp>

namespace GUI
{
    class Gui : public godot::CanvasLayer
    {
        GDCLASS(Gui, godot::CanvasLayer);
    public:
        Gui() = default;
        ~Gui() = default;
        void _ready() override;
        void _notification(int notification);
        static void _bind_methods(){}
    };
}
