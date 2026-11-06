#pragma once

#include <memory>

namespace galaxias
{

class IMoveable;

class IUI
{
public:
    virtual ~IUI() = default;

    static std::unique_ptr<IUI> create(int argc, char* argv[]);

    virtual void addObject(std::unique_ptr<IMoveable>&& moveable) = 0;

    virtual int run() = 0;

    virtual bool waitUntilRunning() = 0;
    virtual void requestStop() = 0;
};

} // namespace galaxias
