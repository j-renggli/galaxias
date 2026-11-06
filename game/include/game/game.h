#pragma once

#include <memory>

namespace galaxias
{

class Game
{
public:
    Game();
    ~Game();

    int Run(int argc, char* argv[]);

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace galaxias
