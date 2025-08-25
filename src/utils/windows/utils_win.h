#pragma once
#if defined(_WIN32) || defined(_WIN64)
#include <Windows.h>

namespace Utils{
LRESULT CALLBACK MySubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData);

void syncHwnd(const HWND hwnd_passing, const HWND hwnd_syncing);
} // End of namespace Utils
#endif