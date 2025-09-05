#pragma once
#include <iostream>
#include "game/controller/Game.h"
#include "config/Config.h"
#include "render/Render.h"
#include "input/Input.h"

int main(int argc, char **argv)
{
    std::cout << "Welcome to c-mini-world!\n";
    Game game;
    Config config(argc, argv);
    Render render(config.draw_method());
    render.draw_frame(game.get_grid(), game.get_present_day(), game.is_production_day());
    Input input(config.draw_method());
    while (true)
    {
        switch (input.read().code)
        {
        case Input::Code::EXIT:
            return 0;
        }
        Game::TurnResult turn_result = game.run_interactive();
        render.draw_frame(game.get_grid(), game.get_present_day(), game.is_production_day());
        if (turn_result != Game::TurnResult::NO_WINNER)
        {
            render.draw_summary(turn_result);
            return 0;
        }
      }
}
