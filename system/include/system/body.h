#pragma once

#include <orbit/centerofmass.h>

namespace galaxias
{

namespace qty = math::quantity;

namespace system
{

class IBody
{
public:
    virtual ~IBody() {}

    virtual qty::Kilogram mass() const = 0;

    virtual qty::Metre sphereOfInfluence() const = 0;
};

} // namespace system
} // namespace galaxias
