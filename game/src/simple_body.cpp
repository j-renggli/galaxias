#include "simple_body.h"

#include <system/body.h>

namespace galaxias
{

SimpleBody::SimpleBody(const std::shared_ptr<system::IBody>& body)
    : Sphere(3)
    , body_{body} //,currentPos_{}
{
}

void SimpleBody::update(double targetTime)
{
}

} // namespace galaxias
