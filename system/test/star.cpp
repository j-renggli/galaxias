#include "../src/bodies/star.h"
#include "body_utils.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using namespace galaxias;
using namespace system;

TEST_CASE("Star constructor")
{
    constexpr double absMag{7.81332869301078858};
    math::rng::Random rng{1};
    Star star{std::move(rng)};
    CHECK(star.mass().value() == Catch::Approx{9.4055288179218e29});
    CHECK(star.radius().value() == Catch::Approx{0.68305968655349858});
    CHECK(star.radius().base().value() == Catch::Approx{4.75643148254e8});
    CHECK(star.classification() == Star::Classification::K);
    CHECK(star.temperature().value() == Catch::Approx{3423.7218});
    CHECK(star.luminosity().value() == Catch::Approx{0.05897481588});
    CHECK(star.absoluteMagnitude().value() == Catch::Approx{absMag});
    CHECK(star.absoluteMagnitude().value() == star.apparentMagnitude(Parsec{10.}).value());
    CHECK(star.apparentMagnitude(Parsec{1.}).value() == Catch::Approx{absMag - 5.});
    CHECK(star.apparentMagnitude(Parsec{100.}).value() == Catch::Approx{absMag + 5.});
    CHECK(star.colour().hex() == "0xffc485ff");
}

TEST_CASE("Star orbital elements")
{
    math::rng::Random rng{1};
    constexpr double mu = 6.2775320989455466496e19;
    constexpr double period1 = 8866258.7983808871358633;
    constexpr double alpha1 = 2e-11;
    const orbit::Vector h1{-498858020923420.0625, 1371397982719560.0, 1002960221340511.25};

    Star star{std::move(rng)};
    {
        constexpr double lu = 5e10;
        constexpr double t0 = 0.;
        INFO(lu << " / " << t0);
        star.setOrbitalElements(lu, t0);
        auto com = star.centerOfMass();
        REQUIRE(com != nullptr);
        checkCenterOfMass(*com, mu, t0, period1, alpha1, h1);
    }

    {
        constexpr double lu = 10e10;
        constexpr double t0 = 0.;
        INFO(lu << " / " << t0);
        star.setOrbitalElements(lu, t0);
        auto com = star.centerOfMass();
        REQUIRE(com != nullptr);
        constexpr double period = 25077566.88036006689071655;
        constexpr double alpha = 1e-11;
        const orbit::Vector h{-705491778888501.75, 1939449626573105.5, 1418399947540472.25};
        checkCenterOfMass(*com, mu, t0, period, alpha, h);
    }

    {
        constexpr double lu = 5e10;
        constexpr double t0 = 10.;
        INFO(lu << " / " << t0);
        star.setOrbitalElements(lu, t0);
        auto com = star.centerOfMass();
        REQUIRE(com != nullptr);
        checkCenterOfMass(*com, mu, t0, period1, alpha1, h1);
    }
}
