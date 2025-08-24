#include <iostream>
#include <string>

#include "input.h"

bool RawInputWindow::init(){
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
    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Utilities");
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, 0);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, 0);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, 20);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, 20);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FOCUSABLE_BOOLEAN, true);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_MOUSE_GRABBED_BOOLEAN, false);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, true);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_UTILITY_BOOLEAN, true); // Utility windows are hidden in the taskbar
    this->mUtilityWindow = SDL_CreateWindowWithProperties(props);
    // SDL_SetWindowPosition(this->mUtilityWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    // SDL_ShowWindow(this->mUtilityWindow);
    printf("Created Utility SDL window: (%p)\n", this->mUtilityWindow);
    return true;
}

void RawInputWindow::loop(){
    SDL_Event event;
    while (!this->mDone.load()){
        this->handle_event(event);
        SDL_WaitEvent(&event); // Halt execution until user input
    }
}

void RawInputWindow::handle_event(SDL_Event &event){
    int kb_count;
    std::string str;

    switch (event.type)
    {
    case SDL_EVENT_KEY_DOWN:
        // keyPress(event.key.which, event.key.key);
        SDL_GetKeyboards(&kb_count);
        str = "\nkey:"   + std::string(SDL_GetKeyName(event.key.key))
            + "\nwhich:" + std::to_string(event.key.which)
            + "\ncount:" + std::to_string(kb_count)
            + "\nPRESSED=================";
        std::cout << str;
        break;
    case SDL_EVENT_KEY_UP:
        // keyRelease(event.key.which, event.key.key);
        SDL_GetKeyboards(&kb_count);
        str = "\nkey:"   + std::string(SDL_GetKeyName(event.key.key))
            + "\nwhich:" + std::to_string(event.key.which)
            + "\ncount:" + std::to_string(kb_count)
            + "\nRELEASED=================";
        std::cout << str;
        if (SDLK_ESCAPE == event.key.key){
            SDL_Quit();
        }
        break;
    default:
        break;
    }
}