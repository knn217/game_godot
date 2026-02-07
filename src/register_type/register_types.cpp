// Local headers
#include "register_types.h"
#include "signal/signal_manager.h"
#include "app/app.h"
#include "connection/lobby.h"

// Dependencies
#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>
#include <godot_cpp/classes/engine.hpp>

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
    ClassDB::register_runtime_class<GUI::MainMenu>();
    ClassDB::register_runtime_class<Lobby>();

    SignalManager* signal_manager = memnew(SignalManager);
    // App* app = memnew(App);
    godot::Engine::get_singleton()->register_singleton("SignalManager", SNGLTON_PTR(SignalManager));
    // godot::Engine::get_singleton()->register_singleton("App", SNGLTON_PTR(App));
}

void uninitialize_example_module(ModuleInitializationLevel p_level) {
    if (p_level != MODULE_INITIALIZATION_LEVEL_SCENE) {
        return;
    }

    // godot::Engine::get_singleton()->unregister_singleton("App");
    godot::Engine::get_singleton()->unregister_singleton("SignalManager");
    // memdelete(SNGLTON_PTR(App));
    memdelete(SNGLTON_PTR(SignalManager));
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