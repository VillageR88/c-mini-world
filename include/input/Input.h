#pragma once
#include <iostream>
#include "config/Config.h"

class Input
{
private:
    Config::DrawMethod draw_method_;

public:
    enum class Code
    {
        EXIT,
        CONTINUE
    };
    struct InputData
    {
        Code code;
        std::string raw;
    };
    explicit Input(Config::DrawMethod draw_method);
    InputData read();
};
