#if defined(_WIN32) || defined(_WIN64)
/*
// Local headers
#include "log/log.hpp"
#include "utils_win.h"

// C++ standard
#include <Windows.h>
#include <commctrl.h> // for SetWindowSubclass
#include <iostream>

#define SUBCLASS_SYNC_USER_DATA_HWND    "hwnd_syncing"

namespace Utils{
bool catchMsg(UINT msg){
    bool result{false};
    switch(msg)
    {
    // case WM_NCPAINT:
    // case WM_ERASEBKGND:
    // case WM_NCCALCSIZE:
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
    // Filter out messages that can create render offset, artfacts, ...
    // No passing these messages to the hwnd_syncing window
    // if (catchMsg(msg)){
    //     // Let the hwnd_passing process the message normally
    //     return DefSubclassProc(hwnd_passing, msg, wParam, lParam);
    // }

    auto result = DefSubclassProc(hwnd_passing, msg, wParam, lParam);

    // Forward the *exact same* message to user data hwnd_syncing
    HWND hwnd_syncing = (HWND)GetProp(hwnd_passing, SUBCLASS_SYNC_USER_DATA_HWND);
    if (hwnd_syncing)
    {
        // SendMessage's message is processed right away, no waiting for hwnd_syncing's message queue
        // PostMessage is posted to message queue but returns right away, no need for to wait for process
        // - SendMessage: Message is processed faster
        // - PostMessage: Sending thread gets back to work faster
        SendMessage(hwnd_syncing, msg, (WPARAM)hwnd_passing, lParam);
        DBG_LOG_STD_PRINTF("Sent message (%u) to hwnd_syncing afterward\n", msg);
    }

    // Let the hwnd_passing process the message normally
    return result;
}

void syncHwnd(const HWND hwnd_passing, const HWND hwnd_syncing){
    // Put the synced Hwnd to the passing Hwnd's user data
    SetProp(hwnd_passing, SUBCLASS_SYNC_USER_DATA_HWND, (HANDLE)hwnd_syncing);
    SetWindowSubclass(hwnd_passing, MySubclassProc, 1, 0);
}

std::wstring GetWindowTitle(HWND hWnd) {
    const int MAX_TITLE_LENGTH = 256; // Define a suitable buffer size
    wchar_t title[MAX_TITLE_LENGTH];

    if (GetWindowTextW(hWnd, title, MAX_TITLE_LENGTH) > 0) {
        return std::wstring(title);
    } else {
        // Handle cases where no title is found or an error occurs
        return L""; 
    }
}

void deregister_raw_kb_device(HWND hwnd) {
    RAWINPUTDEVICE rid{};
    rid.usUsagePage = 0x01; // HID_USAGE_PAGE_GENERIC
    rid.usUsage = 0x06; // HID_USAGE_GENERIC_KEYBOARD
    rid.dwFlags = RIDEV_REMOVE;
    rid.hwndTarget = nullptr;

    RegisterRawInputDevices(&rid, 1, sizeof(RAWINPUTDEVICE));
}

} // End of namespace Utils
//*/
#endif