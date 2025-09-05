#pragma once

class Entity
{
private:
    bool can_spawn_entity_;
    bool can_move_;
    bool can_fight_;
    char symbol_;
    int side_;

public:
    explicit Entity(bool can_spawn_entity, bool can_move, bool can_fight, char symbol, int side);
    bool can_move() const;
    bool can_spawn_entity() const;
    char get_symbol() const;
    int get_side() const;
};
