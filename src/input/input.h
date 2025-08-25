#pragma once

#include <atomic>
#include <SDL3/SDL.h>

#define SDL_EVENT_FOCUS_CUSTOM      SDL_EVENT_FIRST // This event is unused, we can use this to signal focus
class RawInputWindow
{
public:
    RawInputWindow(){};
    ~RawInputWindow(){};
    bool init();
    void deInit(){};
    void sync(std::int64_t win_handle);
    bool create_window();
    void destroy_window();
    void update();
    void loop();
    void handle_event(SDL_Event &event);
    void signal_focus();
    void signal_done();
private:
    void focus();
    void recreate();

    std::atomic<bool> mDone{false};
    SDL_Window* mUtilityWindow{nullptr}; // Use an SDL utility window for reading inputs
    std::string mWinHandleStr{};
    void* mHandle{nullptr};
    unsigned long mXwindow{};
};