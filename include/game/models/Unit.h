#pragma once
#include "game/models/Entity.h"

class Unit : public Entity
{

public:
    explicit Unit(char symbol, int side);
};