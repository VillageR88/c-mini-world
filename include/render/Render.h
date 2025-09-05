#pragma once
#include <optional>
#include "game/models/Entity.h"
#include "game/controller/Game.h"
#include "config/Config.h"

class Render
{
private:
    Config::DrawMethod draw_method_;

public:
    explicit Render(Config::DrawMethod draw_method);
    void draw_frame(const std::optional<Entity> (&grid)[10][10], int present_day, bool is_production_day);
    void draw_summary(Game::TurnResult turn_result);
};
