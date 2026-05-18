#pragma once

#include <math/bounded_quantity.h>
#include <math/derived_quantity.h>

namespace galaxias
{
namespace system
{

namespace qty = math::quantity;
namespace ratio = math::unit::ratio;
namespace pos = qty::positive;

namespace detail
{

using Magnitude =
    math::unit::Unit<ratio::Zero, ratio::Zero, ratio::Zero, ratio::Zero, ratio::Zero, ratio::Zero, ratio::One>;

} // namespace detail

class SolarRadius : public qty::DerivedQuantity<pos::Metre>
{
public:
    static constexpr double factor{6.96342e8};
    SolarRadius(double x)
        : DerivedQuantity(x, factor)
    {
    }
};

class SolarMass : public qty::DerivedQuantity<pos::Kilogram>
{
public:
    static constexpr double factor{1.9885e30};
    SolarMass(double x)
        : DerivedQuantity(x, factor)
    {
    }

    SolarMass(const Base::Base& base)
        : DerivedQuantity(base.value() / factor, factor)
    {
    }
};

class SolarLuminosity : public qty::DerivedQuantity<pos::Watt>
{
public:
    static constexpr double factor{3.828e26};
    SolarLuminosity(double x)
        : DerivedQuantity(x, factor)
    {
    }
};

using BolometricMagnitude = qty::Quantity<double, detail::Magnitude>;
using ApparentMagnitude = qty::Quantity<double, detail::Magnitude>;

} // namespace system
} // namespace galaxias
