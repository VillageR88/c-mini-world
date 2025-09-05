#include "game/models/Entity.h"

Entity::Entity(bool can_spawn_entity, bool can_move, bool can_fight, char symbol, int side) : can_spawn_entity_(can_spawn_entity),
                                                                                              can_move_(can_move),
                                                                                              can_fight_(can_fight),
                                                                                              symbol_(symbol),
                                                                                              side_(side) {};

bool Entity::can_move() const
{
    return can_move_;
}

bool Entity::can_spawn_entity() const
{
    return can_spawn_entity_;
}

char Entity::get_symbol() const
{
    return symbol_;
}

int Entity::get_side() const
{
    return side_;
}
