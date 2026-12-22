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

    std::optional<orbit::GravitationalParam> parentMu;
    if (auto parent = parent_.lock())
    {
        if (auto pcom = parent->centerOfMass(); pcom != std::nullopt)
        {
            parentMu = parent->centerOfMass()->gravitationalParam();
        }
    }
    orbit::CenterOfMass com(bodyMu, t0, oe, parentMu);

    solver_ = orbit::IUniversalKeplerSolver::create(std::move(com));
}

orbit::coordinates::Cartesian Body::coordinatesAt(const qty::Second& time) const
{
    if (!solver_)
    {
        throw std::runtime_error("No solver set, did you call setOrbitalElements ?");
    }

    return solver_->coordinatesAt(time);
}

std::vector<std::shared_ptr<IBody>> Body::satellites() const
{
    std::vector<std::shared_ptr<IBody>> satellites;
    satellites.reserve(children_.size());
    std::ranges::transform(children_,
                           std::back_inserter(satellites),
                           [](const std::shared_ptr<Body>& body) -> std::shared_ptr<IBody> { return body; });
    return satellites;
}

std::optional<orbit::CenterOfMass> Body::centerOfMass() const
{
    if (!solver_)
    {
        return std::nullopt;
    }

    return solver_->centerOfMass();
}

} // namespace system
} // namespace galaxias
