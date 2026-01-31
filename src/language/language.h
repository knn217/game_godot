#pragma once

// Local headers
#include "define.h"
#include "singleton/singleton.h"
#include "generated/language_generated.h"

// Dependencies
#include <mio/mmap.hpp>
#include <godot_cpp/variant/string.hpp>

// C++ standard
#include <vector>
#include <string>

#define GET_LANG_STRINGVIEW(index)      SNGLTON(LanguageManager)._get_entry(index)
#define GET_LANG_GDSTRING(index)        godot::String::utf8(GET_LANG_STRINGVIEW(index).data(), GET_LANG_STRINGVIEW(index).size())
#define GET_LANG_STRING(index)          std::string(GET_LANG_STRINGVIEW(index))
#define GET_LANG_CSTR(index)            (GET_LANG_STRINGVIEW(index).data())

using LanguageVec = std::vector<std::string>;

class LanguageManager : public Singleton<LanguageManager>
{
public:
    LanguageManager(){}
    ~LanguageManager(){}

    bool _lang_try_load(std::string const &lang_file_path, std::string const &mmap_path);
    bool _lang_export_flatbuf(std::string const &lang_file_path, std::string const &out_mmap_path);
    bool _load_mmap(std::string const &mmap_path);
    bool _is_loaded() const { return this->_lang_data != nullptr; }
    std::string_view _get_entry(uint32_t index) const;
    size_t _count() const;
private:
    LanguageVec _generate_key_vector();

    mio::mmap_source _lang_mmap_src;      // Owns the memory mapping
    const LanguagePack* _lang_data = nullptr; // View into that memory
};
