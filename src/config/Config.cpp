#include "config/Config.h"
#include <string>

Config::Config(int argc, char **argv) : draw_method_(parse_draw_method(argc, argv)) {};

Config::DrawMethod Config::parse_draw_method(int argc, char **argv)
{
#if defined(MODE_GUI_WIN)
    return DrawMethod::GUI;
#endif
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--gui")
            return DrawMethod::CONSOLE;
    }
    return DrawMethod::CONSOLE;
}

Config::DrawMethod Config::draw_method() const
{
    return draw_method_;
}