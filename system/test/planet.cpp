#include "../src/bodies/planet.h"
#include "body_utils.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using namespace galaxias;
using namespace system;

TEST_CASE("Planet constructor")
{
    math::rng::Random rng{1};
    Planet planet{std::move(rng)};
    CHECK(planet.mass().value() == Catch::Approx{2.73519241177e25});
    CHECK(planet.radius().value() == Catch::Approx{1.8210732e7});
    CHECK(planet.uid() == 0x65094a0ab526fa3a);
    CHECK(planet.parent() == nullptr);
    CHECK(planet.children().empty());
    CHECK(planet.centerOfMass() == nullptr);
}

TEST_CASE("Planet orbital elements")
{
    math::rng::Random rng{1};
    constexpr double mu = 1.82554947138842725e15;
    constexpr double period1 = 1.64413725995166948;
    constexpr double alpha1 = 0.00002;
    const orbit::Vector h1{-2690167314.42797327041625977, 7395471002.66222763061523438, 5408614659.79291152954101562};

    Planet planet{std::move(rng)};
    {
        constexpr double lu = 5e4;
        constexpr double t0 = 0.;
        INFO(lu << " / " << t0);
        planet.setOrbitalElements(lu, t0);
        auto com = planet.centerOfMass();
        REQUIRE(com != nullptr);
        checkCenterOfMass(*com, mu, t0, period1, alpha1, h1);
    }

    {
        constexpr double lu = 10e4;
        constexpr double t0 = 0.;
        INFO(lu << " / " << t0);
        planet.setOrbitalElements(lu, t0);
        auto com = planet.centerOfMass();
        REQUIRE(com != nullptr);
        constexpr double period = 4.65032242285318009;
        constexpr double alpha = 0.00001;
        const orbit::Vector h{
            -3804471101.11684608459472656, 10458775392.10187530517578125, 7648936205.52907943725585938};
        checkCenterOfMass(*com, mu, t0, period, alpha, h);
    }

    {
        constexpr double lu = 5e4;
        constexpr double t0 = 10.;
        INFO(lu << " / " << t0);
        planet.setOrbitalElements(lu, t0);
        auto com = planet.centerOfMass();
        REQUIRE(com != nullptr);
        checkCenterOfMass(*com, mu, t0, period1, alpha1, h1);
    }
}
