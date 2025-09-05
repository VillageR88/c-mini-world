#include "game/controller/Game.h"
#include "game/models/Unit.h"

Game::Game() : gen(std::random_device{}())
{
    simulate_one_day();
};

const std::optional<Entity> (&Game::get_grid() const)[10][10]
{
    return world.get_grid();
}

int Game::get_present_day() const
{
    return world.get_present_day();
}

bool Game::is_production_day() const
{
    return world.is_production_day();
}

Game::TurnResult Game::get_winner()
{
    TurnResult winner = TurnResult::NO_WINNER;
    for (int y = 0; y < 10; y++)
    {
        for (int x = 0; x < 10; x++)
        {
            if (world.get_grid()[y][x].has_value())
            {
                if (winner == TurnResult::NO_WINNER)
                {
                    winner = (TurnResult)world.get_grid()[y][x].value().get_side();
                }
                else if (winner != (TurnResult)world.get_grid()[y][x].value().get_side())
                {
                    return TurnResult::NO_WINNER;
                }
            }
        }
    }
    return winner;
}

Game::TurnResult Game::run_interactive()
{
    simulate_next_day();
    return get_winner();
}

int Game::get_50_50_roll()
{
    std::uniform_int_distribution<> dist(0, 1);
    return dist(gen);
}

int Game::get_random_scan_int(int possibilities_length)
{
    std::uniform_int_distribution<> dist(0, possibilities_length - 1);
    return dist(gen);
}

Game::ScanResult Game::perimeter_scan(const std::optional<Entity> (&grid)[10][10], int x, int y, bool condition, Seek seek)
{
    ScanResult scan_result;
    if (condition)
    {
        int first_sector_x = x - 1;
        int first_sector_y = y - 1;

        for (
            int vertical = first_sector_y;
            vertical < first_sector_y + 3;
            vertical++)
            for (
                int horizontal = first_sector_x;
                horizontal < first_sector_x + 3;
                horizontal++)
            {
                if (horizontal < 0 || horizontal > 9)
                    continue;
                if (vertical < 0 || vertical > 9)
                    continue;
                if (seek == Seek::FREECELL && grid[vertical][horizontal].has_value())
                    continue;
                if (seek == Seek::FIND_ENEMY)
                {
                    if (!grid[vertical][horizontal] || !grid[y][x])
                        continue;
                    if (grid[vertical][horizontal].value().get_side() == grid[y][x].value().get_side())
                        continue;
                }
                scan_result.possible_locations[scan_result.possibilities_length][0] = vertical;
                scan_result.possible_locations[scan_result.possibilities_length][1] = horizontal;
                scan_result.possibilities_length++;
            }
    }
    return scan_result;
}

void Game::produce_units(const std::optional<Entity> (&grid)[10][10])
{
    for (int y = 0; y < 10; y++)
    {
        for (int x = 0; x < 10; x++)
        {
            const std::optional<Entity> &entity = grid[y][x];
            ScanResult scan_result = perimeter_scan(grid, x, y, entity.has_value() && entity.value().can_spawn_entity(), Seek::FREECELL);
            if (scan_result.possibilities_length == 0)
                continue;
            int rolled_action = get_random_scan_int(scan_result.possibilities_length);
            int r_y = scan_result.possible_locations[rolled_action][0];
            int r_x = scan_result.possible_locations[rolled_action][1];
            char unit_symbol = std::tolower(entity.value().get_symbol());
            int unit_side = entity.value().get_side();
            const std::optional<Unit> unit = Unit::Unit(unit_symbol, unit_side);
            World::Attorney::set_cell(world, r_x, r_y, unit);
            World::Attorney::set_movement_phase(world, r_x, r_y, World::MovementPhase::SKIP);
        }
    }
}

void Game::fight(const std::optional<Entity> (&grid)[10][10])
{
    for (int y = 0; y < 10; y++)
    {
        for (int x = 0; x < 10; x++)
        {
            const std::optional<Entity> &entity = grid[y][x];
            ScanResult scan_result = perimeter_scan(grid, x, y, entity.has_value(), Seek::FIND_ENEMY);
            if (scan_result.possibilities_length == 0)                                 //  reuse
                continue;                                                              //  reuse
            int rolled_action = get_random_scan_int(scan_result.possibilities_length); //  reuse
            int r_y = scan_result.possible_locations[rolled_action][0];                //  reuse
            int r_x = scan_result.possible_locations[rolled_action][1];                //  reuse
            if (get_50_50_roll())
                World::Attorney::set_cell(world, r_x, r_y, std::nullopt);
            else
                World::Attorney::set_cell(world, x, y, std::nullopt);
        }
    }
}

void Game::move(const std::optional<Entity> (&grid)[10][10])
{
    for (int y = 0; y < 10; y++)
    {
        for (int x = 0; x < 10; x++)
        {
            const std::optional<Entity> &entity = grid[y][x];
            ScanResult scan_result = perimeter_scan(grid, x, y, entity.has_value() && entity.value().can_move(), Seek::FREECELL);
            if (World::Attorney::get_movement_phase(world, x, y) == World::MovementPhase::SKIP)
                continue;
            if (scan_result.possibilities_length == 0)                                        //  reuse
                continue;                                                                     //  reuse
            int rolled_action = get_random_scan_int(scan_result.possibilities_length);        //  reuse
            int r_y = scan_result.possible_locations[rolled_action][0];                       //  reuse
            int r_x = scan_result.possible_locations[rolled_action][1];                       //  reuse
            World::Attorney::set_cell(world, r_x, r_y, entity);                               //  reuse
            World::Attorney::set_movement_phase(world, r_x, r_y, World::MovementPhase::SKIP); //  reuse
            World::Attorney::set_cell(world, x, y, std::nullopt);
        }
    }
}

void Game::proceed_time()
{
    World::Attorney::proceed_time(world);
}

void Game::erase_all_movement_phase_data()
{
    for (int y = 0; y < 10; ++y)
        for (int x = 0; x < 10; ++x)
            World::Attorney::set_movement_phase(world, x, y, World::MovementPhase::MOVE);
}

void Game::simulate_one_day()
{
    const std::optional<Entity>(&g)[10][10] = world.get_grid();
    if (world.is_production_day())
        produce_units(g);
    fight(g);
    move(g);
    erase_all_movement_phase_data();
}

void Game::simulate_next_day()
{
    proceed_time();
    simulate_one_day();
}
