#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#elif defined(__linux__)
#endif

#include <godot_cpp/core/memory.hpp>

#include "utils.h"

namespace Utils{
    std::string SDL_getWinHandle(SDL_Window* window, void* &handle, unsigned long &xwindow)
    {
        std::string win_handle{"Default Handle"};
#if defined(_WIN32) || defined(_WIN64)
        HWND hwnd = (HWND)SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WIN32_HWND_POINTER, NULL);
        if (hwnd) {
            handle = (void *)hwnd;
            win_handle = std::to_string((unsigned long long)hwnd);
        }
#elif defined(__linux__)
        if (SDL_strcmp(SDL_GetCurrentVideoDriver(), "x11") == 0) {
            handle = (void *)SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_X11_DISPLAY_POINTER, NULL);
            xwindow = (unsigned long)SDL_GetNumberProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0);
            win_handle = std::to_string(xwindow);
        } else if (SDL_strcmp(SDL_GetCurrentVideoDriver(), "wayland") == 0) {
            struct wl_display *display = (struct wl_display *)SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WAYLAND_DISPLAY_POINTER, NULL);
            struct wl_surface *surface = (struct wl_surface *)SDL_GetPointerProperty(SDL_GetWindowProperties(window), SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, NULL);
            // Wayland not implemented
            throw std::logic_error( "wayland not implemented!" );
        }
#endif

        return win_handle;
    }

} // End of namespace Utils