#pragma once

#include <ui/moveable.h>

#include <memory>

namespace galaxias
{

namespace system
{
class IBody;
}

class SimpleBody : public Sphere
{
public:
    SimpleBody(const std::shared_ptr<system::IBody>& body);

    void update(double targetTime) override;

private:
    std::shared_ptr<system::IBody> body_;
};

} // namespace galaxias
