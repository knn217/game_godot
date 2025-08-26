#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#elif defined(__linux__)
#endif

#include <iostream>
#include <string>

#include "utils/utils.h"
#include "input.h"

bool RawInputWindow::init(){
    // [1] Init SDL window
    if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_JOYSTICK | SDL_INIT_GAMEPAD)) { return false; }

    // [2] Set SDL hint
    SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_SHOWN, "1");
    SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_RAISED, "1");
    SDL_SetHint(SDL_HINT_FORCE_RAISEWINDOW, "1");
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
    return true;
}

bool RawInputWindow::create_window(){
    // Setup input window
    SDL_PropertiesID props = SDL_CreateProperties();
    SDL_SetStringProperty(props, SDL_PROP_WINDOW_CREATE_TITLE_STRING, "Utilities");
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_X_NUMBER, 0);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_Y_NUMBER, 0);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_WIDTH_NUMBER, 20);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HEIGHT_NUMBER, 20);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_HIDDEN_BOOLEAN, true);
    SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_FOCUSABLE_BOOLEAN, true);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_MOUSE_GRABBED_BOOLEAN, false);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_BORDERLESS_BOOLEAN, true);
    // SDL_SetNumberProperty(props, SDL_PROP_WINDOW_CREATE_UTILITY_BOOLEAN, true); // Utility windows are hidden in the taskbar
    this->mUtilityWindow = SDL_CreateWindowWithProperties(props);
    this->mWinHandleStr = Utils::SDL_getWinHandle(this->mUtilityWindow, this->mHandle, this->mXwindow);
    // SDL_SetWindowPosition(this->mUtilityWindow, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
    // SDL_ShowWindow(this->mUtilityWindow);
    printf("Created Utility SDL window: (%p) (%p)\n", this->mUtilityWindow, this->mHandle);
    return true;
}

void RawInputWindow::sync(std::int64_t win_handle)
{
#if defined(_WIN32) || defined(_WIN64)
    HWND hwnd_godot = HWND(win_handle);
    if (!IsWindow(hwnd_godot)) {
        printf("godot window HWND(%p) is NOT valid\n", hwnd_godot);
        return;
    }
    // hwnd_godot is a valid window handle
    printf("godot window HWND(%p) is valid\n", hwnd_godot);
    Utils::syncHwnd(hwnd_godot, HWND(this->mHandle));
    std::wstring godot_title = Utils::GetWindowTitle(hwnd_godot);
    std::wstring SDL_title = Utils::GetWindowTitle(HWND(this->mHandle));
    printf("Done syncing, now events will be passed from:\n\
        (%ls)(%p) -> (%ls)(%p)\n", godot_title.c_str(), hwnd_godot, SDL_title.c_str(), this->mHandle);
#endif
}

void RawInputWindow::destroy_window()
{
    SDL_DestroyWindow(this->mUtilityWindow);
    this->mUtilityWindow = nullptr;
    this->mDone.store(false);
}

void RawInputWindow::signal_done()
{
    this->mDone.store(true);
    SDL_Event quit{SDL_EVENT_QUIT};
    SDL_PushEvent(&quit);
    // SDL_Quit();
}

void RawInputWindow::signal_focus()
{
    // Send a signal for focus, this thread need to do the focusing
    SDL_Event focus{SDL_EVENT_FOCUS_CUSTOM};
    SDL_PushEvent(&focus);
};

void RawInputWindow::focus()
{
    printf("Giving SDL Window focus\n");
    bool result = SDL_RaiseWindow(this->mUtilityWindow);
    const char * error = SDL_GetError();
    printf("%s", error);
    printf("Raised window: (%s)\n", result ? "Success" : "Failed");

};

void RawInputWindow::recreate()
{
    this->destroy_window();
    this->create_window();
};

void RawInputWindow::update(){
    SDL_Event events[10];
    {
#if defined(_WIN32) || defined(_WIN64)
        HWND active = GetActiveWindow();
        HWND focus = GetFocus();
        HWND foreground = GetForegroundWindow();
        printf("active: (%p)\n", active);
        printf("focus: (%p)\n", focus);
        printf("foreground: (%p)\n", foreground);
#endif
        SDL_PumpEvents();
        SDL_PeepEvents(events, 10, SDL_PEEKEVENT, SDL_EVENT_FIRST, SDL_EVENT_LAST);
        for (auto event : events){
            this->handle_event(event);
            // printf("SDL found event: (%d)\n", event.type);
        }
    }
}

void RawInputWindow::loop(){
    SDL_Event event;
    while (!this->mDone.load()){
#if defined(_WIN32) || defined(_WIN64)
        HWND active = GetActiveWindow();
        HWND focus = GetFocus();
        printf("active: (%p)\n", active);
        printf("focus: (%p)\n", focus);
#endif
        this->handle_event(event);
        printf("SDL found event: (%d)\n", event.type);
        // SDL_WaitEventTimeout(&event, 100); // Halt execution until user input, or after 100ms (to prevent deadlock)
        SDL_WaitEvent(&event); // Halt execution until user input
    }
}

void RawInputWindow::handle_event(SDL_Event &event){
    int kb_count;
    std::string str;

    switch (event.type)
    {
    case SDL_EVENT_FOCUS_CUSTOM:
        this->focus();
        // Focus not working, use recreate to gain back focus for now
        // this->recreate();
        break;
    case SDL_EVENT_KEY_DOWN:
        // keyPress(event.key.which, event.key.key);
        SDL_GetKeyboards(&kb_count);
        str = "\nkey:"   + std::string(SDL_GetKeyName(event.key.key))
            + "\nwhich:" + std::to_string(event.key.which)
            + "\ncount:" + std::to_string(kb_count)
            + "\nPRESSED=================\n";
        std::cout << str;
        break;
    case SDL_EVENT_KEY_UP:
        // keyRelease(event.key.which, event.key.key);
        SDL_GetKeyboards(&kb_count);
        str = "\nkey:"   + std::string(SDL_GetKeyName(event.key.key))
            + "\nwhich:" + std::to_string(event.key.which)
            + "\ncount:" + std::to_string(kb_count)
            + "\nRELEASED=================\n";
        std::cout << str;
        break;
    default:
        break;
    }
}