#include "register_types.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/classes/engine.hpp>

#include "signal/signal_manager.h"
#include "app/app.h"

using namespace godot;

void initialize_example_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    // Normal classes call their methods in both editor and runtime
    // Runtime classes call their methods only in runtime
    ClassDB::register_runtime_class<SignalManager>();
    ClassDB::register_runtime_class<App>();
    ClassDB::register_runtime_class<GUI::Gui>();
    ClassDB::register_runtime_class<GUI::GuiDebug>();
    ClassDB::register_runtime_class<GUI::MainMenu>();

    SignalManager* signal_manager = memnew(SignalManager);
    // App* app = memnew(App);
    godot::Engine::get_singleton()->register_singleton(StringName("SignalManager"), SignalManager::_get_singleton_ptr());
    // godot::Engine::get_singleton()->register_singleton(StringName("App"), App::_get_singleton_ptr());

}

void uninitialize_example_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    // godot::Engine::get_singleton()->unregister_singleton(StringName("App"));
    godot::Engine::get_singleton()->unregister_singleton(StringName("SignalManager"));
    // memdelete(App::_get_singleton_ptr());
    memdelete(SignalManager::_get_singleton_ptr());
}

extern "C" {
// Initialization.
GDExtensionBool GDE_EXPORT example_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
    godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

    init_obj.register_initializer(initialize_example_module);
    init_obj.register_terminator(uninitialize_example_module);
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

    return init_obj.init();
}
}