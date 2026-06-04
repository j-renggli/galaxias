#include "body.h"

#include <math/rng/prng.h>

namespace angle = galaxias::math::quantity::angle;

namespace galaxias
{

using Rng = math::rng::Random;

namespace system
{

using GravitationalConstant =
    qty::Quantity<double,
                  math::unit::Unit<math::unit::ratio::NegTwo, math::unit::ratio::Three, math::unit::ratio::NegOne>>;
constexpr GravitationalConstant gravitationalConstant{6.67430e-11};
constexpr uint64_t oeMask{0xb9c5d383300af661};

void Body::addChild(const std::shared_ptr<Body>& child)
{
    auto previousParent = child->parent_.lock();
    if (previousParent)
    {
        throw std::logic_error("Child already has a parent, not handled yet !");
    }

    child->parent_ = shared_from_this();
    children_.push_back(child);
}

void Body::setOrbitalElements(const math::quantity::Metre& lu, const qty::Second& t0)
{
    Rng oeRng{uid_ ^ oeMask};
    // Mu for this body is a simple multiplication
    const orbit::GravitationalParam bodyMu = mass() * gravitationalConstant;
    // Eccentricity is < 1 (ellipse), and rather closer to 0
    const orbit::Eccentricity eccentricity{std::pow(oeRng.uniform(math::Range<double>{0., 1.}), 4.)};
    // Given a mean radius of lu, the semi-major axis is lu / (1 - e^2)^1/4, and alpha its inverse
    const orbit::SemiMajorAxis alpha =
        qty::Unitless(std::pow(1. - eccentricity.value() * eccentricity.value(), 1 / 4)) / lu;
    // Inclination is really small in the solar system
    const angle::HalfRadian inclination{std::pow(oeRng.uniform(math::Range<double>{0., 1.}), 4.)};
    // Longitude of the asending node may be anywhere on the circle
    const angle::FullRadian longitude{oeRng.uniform(angle::FullRadian::range())};
    // Longitude of the periapsis may be anywhere on the circle
    const angle::FullRadian periapsis{oeRng.uniform(angle::FullRadian::range())};

    // Now we can assemble the full orbital elements at T = 0
    const orbit::OrbitalElements oe(eccentricity, alpha, inclination, longitude, periapsis);

    std::shared_ptr<orbit::CenterOfMass> parentCom;
    auto parent = parent_.lock();
    if (parent)
    {
        // parentCom = parent->
    }
    com_ = std::make_shared<orbit::CenterOfMass>(bodyMu, t0, oe, parentCom);
}

} // namespace system
} // namespace galaxias
