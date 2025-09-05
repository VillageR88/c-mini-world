#include "game/models/Base.h"

Base::Base(char symbol, int side) : Entity(true,
                                           false,
                                           true,
                                           symbol,
                                           side) {}
