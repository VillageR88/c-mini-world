#include "game/models/World.h"
#include "game/models/Base.h"

World::World()
{
    grid_[0][0] = Base::Base('A', 1);
    grid_[9][9] = Base::Base('B', 2);
    for (int y = 0; y < 10; ++y)
        for (int x = 0; x < 10; ++x)
            movement_phase_coordinates_[y][x] = MovementPhase::MOVE;
}

void World::set_cell(int x, int y, const std::optional<Entity> &e)
{
    grid_[y][x] = e;
}

const World::MovementPhase &World::get_movement_phase(int x, int y) const
{
    return movement_phase_coordinates_[y][x];
}

void World::set_movement_phase(int x, int y, MovementPhase phase)
{
    movement_phase_coordinates_[y][x] = phase;
}

void World::proceed_time()
{
    time_++;
}

const std::optional<Entity> (&World::get_grid() const)[10][10]
{
    return grid_;
}

bool World::is_production_day() const
{
    return time_ % 7 == 1;
}

int World::get_present_day() const
{
    return time_;
}

void World::Attorney::set_cell(World &w, int x, int y, const std::optional<Entity> &e)
{
    w.set_cell(x, y, e);
}

const World::MovementPhase &World::Attorney::get_movement_phase(World &w, int x, int y)
{
    return w.movement_phase_coordinates_[y][x];
}

void World::Attorney::set_movement_phase(World &w, int x, int y, MovementPhase phase)
{
    w.set_movement_phase(x, y, phase);
}

void World::Attorney::proceed_time(World &w)
{
    w.proceed_time();
}