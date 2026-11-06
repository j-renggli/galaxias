#pragma once

#include <ui/linalg.h>

namespace galaxias
{
namespace math
{

template <std::floating_point T>
Mat4<T> makeVulkanLookAtMatrix(const Vec3<T>& camera, const Vec3<T>& target, const Vec3<T>& expectedUp)
{
    constexpr T zero{0.};
    constexpr T one{1.};

    const Vec3<T> forward = (target - camera).normalized();
    const Vec3<T> right = forward.cross(expectedUp).normalized();
    const Vec3<T> trueUp = right.cross(forward);

    Mat4<T> m;
    m << right[0], right[1], right[2], -right.dot(camera), trueUp[0], trueUp[1], trueUp[2], -trueUp.dot(camera),
        -forward[0], -forward[1], -forward[2], forward.dot(camera), zero, zero, zero, one;
    return m;
}

template <std::floating_point T>
Mat4<T> makeVulkanPerspectiveMatrix(T fovRadians, T aspect, T zNear, T zFar)
{
    // Calculate the focal length (scaling factor based on Field of View)
    constexpr T zero{0.};
    constexpr T one{1.};
    const T scale = T(1.) / std::tan(fovRadians / T(2.));
    const T clip = zFar / (zFar - zNear);

    Mat4<T> m;
    m << scale / aspect, zero, zero, zero, zero, -scale, zero, zero, zero, zero, -clip, -zNear * clip, zero, zero, -one,
        zero;
    return m;
}

} // namespace math
} // namespace galaxias
