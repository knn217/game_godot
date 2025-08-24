#pragma once

#include <atomic>
#include <SDL3/SDL.h>

class RawInputWindow
{
public:
    RawInputWindow(){};
    ~RawInputWindow(){};
    bool init();
    void loop();
    void handle_event(SDL_Event &event);
    void deInit(){};
    void done(){ this->mDone.store(true); }
private:
    std::atomic<bool> mDone{false};
    SDL_Window* mUtilityWindow{nullptr}; // Use an SDL utility window for reading inputs
};