#include <godot_cpp/classes/global_constants.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/button.hpp>

#include "utils/utils.h"
#include "gui_debug.h"
#include "input/input_data.h"

namespace GUI{
    void GuiDebug::_ready()
    {
        
    }

    void GuiDebug::_process(double p_delta)
    {
        godot::Engine* engine{ godot::Engine::get_singleton() };
        double FPS = engine->get_frames_per_second();
        this->mFPSCount->set_text(godot::String::num(FPS));
    }

    void GuiDebug::_enter_tree()
    {
        this->set_anchors_and_offsets_preset(Control::PRESET_FULL_RECT);

        // Create containers for positioning on the right
        godot::HBoxContainer    *h_box_container_right_side{nullptr};
        Utils::create_child_node_runtime(this, h_box_container_right_side, "HBoxContainer");
        h_box_container_right_side->set_layout_direction(Control::LAYOUT_DIRECTION_RTL);

        Utils::create_child_node_runtime(this, mDebugTxt, "DebugTxt");
        Utils::create_child_node_runtime(h_box_container_right_side, mFPSCount, "FPSCount");
    }

}