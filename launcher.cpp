#include <iostream>

#include <game/game.h>
#include <orbit/centerofmass.h>
#include <system/system.h>
#include <system/system_identifier.h>
#include <ui/indexed_vertices.h>
#include <ui/moveable.h>
#include <ui/ui.h>

int main(int argc, char* argv[])
{
    galaxias::Game game;

    // try
    {
        return game.Run(argc, argv);
    }
    // catch (const std::exception& exc)
    // {
    //     std::cerr << "Exception caught: " << exc.what();
    // }
}
