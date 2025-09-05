#pragma once

class Config
{
public:
    explicit Config(int argc, char **argv);
    enum class DrawMethod
    {
        CONSOLE,
        GUI
    };

private:
    DrawMethod draw_method_;
    DrawMethod parse_draw_method(int argc, char **argv);

public:
    DrawMethod draw_method() const;
};
