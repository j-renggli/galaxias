#include "../src/ui/matrix.h"

#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

using namespace galaxias;
using namespace math;

TEST_CASE("ProjectionMatrix")
{
    constexpr float fovRad = 3.14159f / 2.f;
    constexpr float aspect = 1.f;
    constexpr float n = 1.f;
    constexpr float f = 2.f;
    const auto proj = makeVulkanPerspectiveMatrix<float>(fovRad, aspect, n, f);
    auto it = proj.data();
    CHECK(*it++ == Catch::Approx(1.f));
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == Catch::Approx(-1.f));
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == Catch::Approx(-f / (f - n)));
    CHECK(*it++ == Catch::Approx(-1.f));
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == Catch::Approx(-(f * n) / (f - n)));
    CHECK(*it++ == 0.f);
}

TEST_CASE("LookAtMatrix")
{
    const auto lookAt = makeVulkanLookAtMatrix<float>({5.0f, -10.0f, 2.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f});
    auto it = lookAt.data();
    CHECK(*it++ == Catch::Approx(0.894427f));
    CHECK(*it++ == Catch::Approx(-0.0787499f));
    CHECK(*it++ == Catch::Approx(0.440225f));
    CHECK(*it++ == 0.f);
    CHECK(*it++ == Catch::Approx(0.447214f));
    CHECK(*it++ == Catch::Approx(0.1575f));
    CHECK(*it++ == Catch::Approx(-0.880451f));
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(*it++ == Catch::Approx(0.984374f));
    CHECK(*it++ == Catch::Approx(0.17609f));
    CHECK(*it++ == 0.f);
    CHECK(*it++ == 0.f);
    CHECK(std::abs(*it++) < 5e-8f);
    CHECK(*it++ == Catch::Approx(-11.3578f));
    CHECK(*it++ == Catch::Approx(1.f));
}
