#pragma once

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/label.hpp>
#include <godot_cpp/classes/h_box_container.hpp>

namespace GUI{
class GuiDebug : public godot::Control
{
    GDCLASS(GuiDebug, godot::Control);
public:
    GuiDebug(){};
    ~GuiDebug(){};
    void _ready() override;
    void _process(double p_delta) override;
    void _enter_tree() override;
    inline void _set_debug_text(godot::String str){ this->mDebugTxt->set_text(str); }
    static void _bind_methods(){}
private:
    godot::Label *mDebugTxt{nullptr};
    godot::Label *mFPSCount{nullptr};
};
}