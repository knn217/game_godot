#include "define.h"
#include "signal_manager.h"

void SignalManager::_bind_methods() {
    ADD_SIGNAL(godot::MethodInfo(SIGNAL_CONFIG_WAIT_DEVICE_DONE));
    ADD_SIGNAL(godot::MethodInfo(SIGNAL_CONFIG_WAIT_INPUT_DONE));
}
