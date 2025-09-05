#include "input/Input.h"
#include <string>

Input::Input(Config::DrawMethod draw_method) : draw_method_(draw_method) {};

Input::InputData Input::read()
{
    switch (draw_method_)
    {
    case Config::DrawMethod::GUI:
    {
        // TODO
    }
    default:
    {
        std::cout << "Hit Enter to continue, or input 'q' to quit: \n";
        InputData input_data;
        std::getline(std::cin, input_data.raw);
        if (input_data.raw == "q" || input_data.raw == "Q")
        {
            std::cout << "Simulation completed";
            input_data.code = Code::EXIT;
        }
        return input_data;
    }
    }
}
