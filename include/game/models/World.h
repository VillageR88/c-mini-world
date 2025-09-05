#pragma once
#include "game/models/Entity.h"
#include "game/models/Base.h"
#include <optional>

class Game;
class World
{
public:
    enum class MovementPhase
    {
        SKIP,
        MOVE
    };

private:
    std::optional<Entity> grid_[10][10];
    int time_ = 1;
    MovementPhase movement_phase_coordinates_[10][10];
    void set_cell(int x, int y, const std::optional<Entity> &e);
    const MovementPhase &get_movement_phase(int x, int y) const;
    void set_movement_phase(int x, int y, MovementPhase phase);
    void proceed_time();

public:
    explicit World();
    const std::optional<Entity> (&get_grid() const)[10][10];
    bool is_production_day() const;
    int get_present_day() const;
    class Attorney
    {
    private:
        static void set_cell(World &w, int x, int y, const std::optional<Entity> &e);
        static const MovementPhase &get_movement_phase(World &w, int x, int y);
        static void set_movement_phase(World &w, int x, int y, MovementPhase phase);
        static void proceed_time(World &w);
        friend class Game;
    };
    friend class Attorney;
};
