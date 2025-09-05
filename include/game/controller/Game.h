#pragma once
#include <optional>
#include <random>
#include "game/models/Entity.h"
#include "game/models/World.h"

class Game
{
public:
    enum class TurnResult
    {
        NO_WINNER,
        PLAYER_1,
        PLAYER_2
    };
    explicit Game();
    const std::optional<Entity> (&get_grid() const)[10][10];
    int get_present_day() const;
    bool is_production_day() const;
    TurnResult get_winner();
    TurnResult run_interactive();

private:
    World world;
    std::mt19937 gen;
    enum class Seek
    {
        FREECELL,
        FIND_ENEMY
    };

    struct ScanResult
    {
        int possible_locations[9][2];
        int possibilities_length = 0;
    };

    Game::ScanResult perimeter_scan(const std::optional<Entity> (&grid)[10][10], int x, int y, bool condition, Seek seek);
    int get_random_scan_int(int possibilities_length);
    int get_50_50_roll();
    void produce_units(const std::optional<Entity> (&grid)[10][10]);
    void fight(const std::optional<Entity> (&grid)[10][10]);
    void move(const std::optional<Entity> (&grid)[10][10]);
    void proceed_time();
    void erase_all_movement_phase_data();
    void simulate_one_day();
    void simulate_next_day();
};
