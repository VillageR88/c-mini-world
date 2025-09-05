#include "game/models/Unit.h"

Unit::Unit(char symbol, int side) : Entity(false,
                                           true,
                                           true,
                                           symbol,
                                           side) {}