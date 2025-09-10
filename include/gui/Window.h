#pragma once
#include <windows.h>

class Window
{

private:
    WNDCLASS wc = {0};

public:
    Window(HINSTANCE h, const char *CLASS_NAME);
};
