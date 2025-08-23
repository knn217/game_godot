#pragma once

#include <SDL3/SDL.h>

class InputReader
{
public:
    InputReader(){};
    ~InputReader(){};
    bool init();
    void update();
    void deInit(){};
private:
    SDL_Window* mUtilityWindow{nullptr}; // Use an SDL utility window for reading inputs
};