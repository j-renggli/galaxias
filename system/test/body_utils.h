#pragma once

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "orbit/centerofmass.h"

using namespace galaxias;

inline void checkCenterOfMass(
    const orbit::CenterOfMass& com, double mu, double t0, double period, double alpha, const orbit::Vector& hExp)
{
    CHECK(com.gravitationalParam().value() == mu);
    CHECK(com.initialTime().value() == t0);
    CHECK(com.orbitType() == orbit::CenterOfMass::OrbitType::Elliptic);
    CHECK(com.orbitalPeriod().low() == 0.);
    CHECK(com.orbitalPeriod().high() == period);

    const auto h = com.initialCoordinates().specificAngularMomentum().value();
    CHECK(h[0] == hExp[0]);
    CHECK(h[1] == hExp[1]);
    CHECK(h[2] == hExp[2]);

    CHECK(com.orbitalElements().alpha_.value() == alpha);
}
