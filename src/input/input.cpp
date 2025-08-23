#include <iostream>

#include "input.h"

bool InputReader::init(){
    // [1] Init SDL window
    if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD)) { return false; }

    // [2] Set SDL hint
#if defined(_WIN32) || defined(_WIN64)
    SDL_SetHint(SDL_HINT_WINDOWS_RAW_KEYBOARD, "1");
#elif defined(__linux__)
#define USE_XINPUT2_KEYBOARD
#define SDL_VIDEO_DRIVER_X11_XINPUT2
#define SDL_VIDEO_DRIVER_X11
    //SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "wayland");
    SDL_SetHint(SDL_HINT_VIDEO_DRIVER, "x11");
    SDL_SetHintWithPriority(SDL_HINT_WINDOWS_RAW_KEYBOARD, "1", SDL_HINT_OVERRIDE);
#endif

    // [3] Setup input window
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FOCUSABLE_BOOLEAN, false);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_MOUSE_GRABBED_BOOLEAN, false);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, true);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_VULKAN_BOOLEAN, true);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_UTILITY_BOOLEAN, true); // Utility windows are hidden in the taskbar
    this->mUtilityWindow = SDL_CreateWindowWithProperties(props);
    printf("Created Utility SDL window: (%p)\n", this->mUtilityWindow);
    return true;
}