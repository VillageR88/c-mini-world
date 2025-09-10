#pragma once
#include <windows.h>

class Callback
{
public:
    static LRESULT CALLBACK WndProc(HWND h, UINT m, WPARAM w, LPARAM l);
};
