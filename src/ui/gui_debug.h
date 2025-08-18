#pragma once

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/label.hpp>

namespace GUI{
    class GuiDebug : public godot::Control
    {
        GDCLASS(GuiDebug, godot::Control);
    public:
        GuiDebug();
        ~GuiDebug() = default;
        void _ready() override;
        void _process(double p_delta) override;
        void _enter_tree() override;
        static void _bind_methods(){}
    private:
        godot::Label *mDebugStr{nullptr};
    };
}