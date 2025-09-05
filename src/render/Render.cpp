#include <cstdio>
#include "render/Render.h"

Render::Render(Config::DrawMethod draw_method) : draw_method_(draw_method) {};

void Render::draw_frame(const std::optional<Entity> (&grid)[10][10], int present_day, bool is_production_day)
{
    switch (draw_method_)
    {
    case Config::DrawMethod::CONSOLE:
        std::printf("%s%d%s\n", "Present day: ", present_day, is_production_day ? " (production day)" : "");
        for (int y = 0; y < 10; y++)
        {
            for (int x = 0; x < 10; x++)
            {
                std::printf("%c", grid[y][x].has_value() ? grid[y][x].value().get_symbol() : '_');
                std::printf("%s", "  ");
            }
            std::printf("%s", "\n");
        }
        break;
    }
}

void Render::draw_summary(Game::TurnResult turn_result)
{
    switch (draw_method_)
    {
    case Config::DrawMethod::CONSOLE:
        std::printf("%s%d%s\n", "Player ", turn_result, " WINS!");
        break;
    }
}