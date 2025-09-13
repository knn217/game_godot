#include "define.h"
#include "signal_manager.h"

void SignalManager::_bind_methods() {
    ADD_SIGNAL(godot::MethodInfo(SIGNAL_REGISTER_WAIT_DEVICE,
            godot::PropertyInfo(godot::Variant::INT, "virtual_device_id")));
    ADD_SIGNAL(godot::MethodInfo(SIGNAL_CONFIG_WAIT_DEVICE_DONE));
}
