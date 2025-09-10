#include "gui/Window.h"
#include "gui/Callback.h"

Window::Window(HINSTANCE h, const char *CLASS_NAME)
{
    wc.lpfnWndProc = Callback::WndProc;
    wc.hInstance = h;
    wc.lpszClassName = (LPCSTR)CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = CreateSolidBrush(RGB(30, 30, 30));
    RegisterClass(&wc);
}