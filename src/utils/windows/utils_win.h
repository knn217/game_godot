#pragma once
#if defined(_WIN32) || defined(_WIN64)
/*
// C++ standard
#include <Windows.h>
#include <string>

namespace Utils{
LRESULT CALLBACK MySubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam, UINT_PTR uIdSubclass, DWORD_PTR dwRefData);

void syncHwnd(const HWND hwnd_passing, const HWND hwnd_syncing);

std::wstring GetWindowTitle(HWND hWnd);

void deregister_raw_kb_device(HWND hwnd);

} // End of namespace Utils
//*/
#endif