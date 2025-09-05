#include "config/Config.h"
#include <string>

Config::Config(int argc, char **argv) : draw_method_(parse_draw_method(argc, argv)) {};

Config::DrawMethod Config::parse_draw_method(int argc, char **argv)

{
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--gui")
            // method = DrawMethod::GUI;  // TODO
            return DrawMethod::CONSOLE; // PLACEHOLDER
    }
    return DrawMethod::CONSOLE;
}

Config::DrawMethod Config::draw_method() const
{
    return draw_method_;
}