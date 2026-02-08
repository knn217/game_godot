#pragma once

// C++ standard
#include <cstdint>
#include <cstddef>

// Path
#define PATH__LANGUAGE                      "res://resources/language/"
#define PATH__LANGUAGE_OUTPUT_MEM_MAP       PATH__LANGUAGE "memmap/"

// File
#define FILE__JSON_LANG_DEFAULT             PATH__LANGUAGE "EN_default.json"
#define FILE__BIN_LANG_DEFAULT              PATH__LANGUAGE_OUTPUT_MEM_MAP "EN_default.json"

// Entries for language pack
enum LanguageEntry : std::size_t {
    e_ntry__gui_start,          // gui.main_menu.buttons
    e_ntry__gui_online,
    e_ntry__gui_settings,
    e_ntry__gui_language,
    e_ntry__gui_inputs,
    e_ntry__gui_audio,
    e_ntry__gui_exit,
    e_ntry__gui_back,
    e_ntry__player,             // gui.player
    e_ntry__control__up,        // gui.controls
    e_ntry__control__down,
    e_ntry__control__m_up,
    e_ntry__control__m_down,
    e_ntry__control__left,
    e_ntry__control__right,
    e_ntry__control__m_left,
    e_ntry__control__m_right,
    e_ntry__control__t_punch,
    e_ntry__control__t_kick,
    e_ntry__control__s_punch,
    e_ntry__control__s_kick,
    e_ntry__control__jump,
    e_ntry__control__shield,
    e_ntry__control__run,

    //===========
    e_ntry__last,
};

