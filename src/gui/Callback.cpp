#include "gui/Callback.h"
#include <string>
#include "game/controller/Game.h"

LRESULT CALLBACK Callback::WndProc(HWND h, UINT m, WPARAM w, LPARAM l)
{
    static Game game;
    HWND btn = (HWND)GetWindowLongPtr(h, GWLP_USERDATA);
    const int BASE_FIT = 10;
    const int UNIT_FIT = 15;

    switch (m)
    {
    case WM_COMMAND:
    {
        if (LOWORD(w) == 1)
        {
            game.run_interactive();
            InvalidateRect(h, nullptr, TRUE);
            UpdateWindow(h);
        }
        break;
    }
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(h, &ps);

        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(255, 255, 255));
        std::string information;
        Game::TurnResult result = game.get_winner();
        if (result == Game::TurnResult::NO_WINNER)
        {
            information = "Day: " + std::to_string(game.get_present_day()) + (game.is_production_day() ? " (production day)" : " ");
        }
        else
        {
            information = "Player " + std::to_string((int)result) + " WINS!";
            EnableWindow(btn, FALSE);
        }
        TextOut(hdc, 50, 40, information.c_str(), information.length());

        HBRUSH dark_gray_brush = CreateSolidBrush(RGB(64, 64, 64));
        HBRUSH light_gray_brush = CreateSolidBrush(RGB(192, 192, 192));
        HBRUSH blue_brush = CreateSolidBrush(RGB(0, 0, 255));
        HBRUSH red_brush = CreateSolidBrush(RGB(255, 0, 0));

        for (size_t y = 50 + 30; y < 550 + 30; y += 50)
        {
            for (size_t x = 50; x <= 450; x += 100)
            {
                SelectObject(hdc, (y - 30) % 100 ? light_gray_brush : dark_gray_brush);
                Rectangle(hdc, x, y, x + 50, y + 50);
                SelectObject(hdc, (y - 30) % 100 ? dark_gray_brush : light_gray_brush);
                Rectangle(hdc, x + 50, y, x + 100, y + 50);
            }
        }
        const std::optional<Entity>(&grid)[10][10] = game.get_grid();
        for (size_t y = 0; y < 10; y += 1)
        {
            for (size_t x = 0; x < 10; x += 1)
            {
                if (!grid[y][x].has_value())
                    continue;
                const Entity &entity = grid[y][x].value();
                SelectObject(hdc, entity.get_side() == 1 ? blue_brush : red_brush);
                const int OBJECT_FIT = entity.can_spawn_entity() ? BASE_FIT : UNIT_FIT;
                Rectangle(hdc, (x + 1) * 50 + OBJECT_FIT, (y + 1) * 50 + 30 + OBJECT_FIT, (x + 2) * 50 - OBJECT_FIT, (y + 2) * 50 + 30 - OBJECT_FIT);
            }
        }

        DeleteObject(dark_gray_brush);
        DeleteObject(light_gray_brush);
        DeleteObject(blue_brush);
        DeleteObject(red_brush);
        EndPaint(h, &ps);
        return 0;
    }
    case WM_GETMINMAXINFO:
    {
        MINMAXINFO *mmi = (MINMAXINFO *)l;
        mmi->ptMinTrackSize.x = 615;
        mmi->ptMinTrackSize.y = 740;
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(h, m, w, l);
}
