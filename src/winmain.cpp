#include <windows.h>
#include <commctrl.h>
#include <dwmapi.h>
#include "gui/Callback.h"
#include "gui/Window.h"

int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR c, int n)
{
    const char *CLASS_NAME = "MyClass";
    const char *APP_NAME = "Mini World";
    const int WIN_WIDTH = 615;
    const int WIN_HEIGHT = 740;

    COLORREF border_color = RGB(45, 45, 45);
    COLORREF title_color = RGB(32, 32, 32);

    INITCOMMONCONTROLSEX icc = {sizeof(INITCOMMONCONTROLSEX), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&icc);

    Window wc = Window::Window(h, CLASS_NAME);
    HWND hwnd = CreateWindow(CLASS_NAME, APP_NAME, WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, WIN_WIDTH, WIN_HEIGHT, 0, 0, h, 0);
    HWND btn = CreateWindow("BUTTON", "Run simulation", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 200, 620, 200, 50, hwnd, (HMENU)1, h, NULL);
    SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)btn);

    DwmSetWindowAttribute(hwnd, DWMWA_USE_IMMERSIVE_DARK_MODE, &border_color, sizeof(border_color));
    DwmSetWindowAttribute(hwnd, DWMWA_CAPTION_COLOR, &title_color, sizeof(title_color));

    ShowWindow(hwnd, n);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessage(&msg, 0, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}
