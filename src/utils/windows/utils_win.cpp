#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>
#include <commctrl.h> // for SetWindowSubclass
#include <iostream>

#include "utils_win.h"

#define SUBCLASS_SYNC_USER_DATA_HWND    "hwnd_syncing"

namespace Utils{
bool catchMsg(UINT msg){
    bool result{false};
    switch(msg)
    {
    // case WM_NCPAINT:
    // case WM_ERASEBKGND:
    case WM_NCCALCSIZE:
    // case WM_WINDOWPOSCHANGING:
    // case WM_SIZE:
    // case WM_WINDOWPOSCHANGED:
    // case WM_PAINT:
        result = true;
        break;
    default:
        result = false;
        break;
    }
    // std::cout << "Passing msg: " << std::hex << msg << std::dec << std::endl;
    return result;
}

LRESULT CALLBACK MySubclassProc(HWND hwnd_passing, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData){
    // Let the hwnd_passing process the message normally first
    LRESULT result = DefSubclassProc(hwnd_passing, msg, wParam, lParam);

    // Filter out messages that can create render offset, artfacts, ...
    // No passing these messages to the parent window
    if (catchMsg(msg)){
        return result;
    }

    // Forward the *exact same* message to user data hwnd_syncing
    HWND hwnd_syncing = (HWND)GetProp(hwnd_passing, SUBCLASS_SYNC_USER_DATA_HWND);
    if (hwnd_syncing)
    {
        // SendMessage's message is processed right away, no waiting for parent's message queue
        // PostMessage is posted to message queue but returns right away, no need for to wait for process
        // - SendMessage: Message is processed faster
        // - PostMessage: Sending thread gets back to work faster
        SendMessage(hwnd_syncing, msg, (WPARAM)hwnd_passing, lParam);
    }

    return result;
}

void syncHwnd(const HWND hwnd_passing, const HWND hwnd_syncing){
    // Put the synced Hwnd to the passing Hwnd's user data
    SetProp(hwnd_passing, SUBCLASS_SYNC_USER_DATA_HWND, (HANDLE)hwnd_syncing);
    SetWindowSubclass(hwnd_passing, MySubclassProc, 1, 0);
}
} // End of namespace Utils
#endif