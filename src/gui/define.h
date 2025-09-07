#pragma once

#define GUI_START           "Start"
#define GUI_SETTINGS        "Settings"
#define GUI_INPUTS          "Inputs"
#define GUI_AUDIO           "Audio"
#define GUI_BACK            "Back"
#define GUI_EXIT            "Exit"

enum Player : std::uint8_t {
    e_all,
    e_p1,
    e_p2,
};

enum Input : std::uint8_t {
    e_up,
    e_down,
    e_left,
    e_right,
    e_jump,
    e_hand,
    e_leg,
};
