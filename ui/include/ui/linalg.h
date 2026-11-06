#pragma once

#include <eigen3/Eigen/Dense>

namespace galaxias
{
namespace math
{

template <typename T>
using Vec3 = Eigen::Vector<T, 3>;
template <typename T>
using Vec4 = Eigen::Vector<T, 4>;

template <typename T>
using Mat3 = Eigen::Matrix<T, 3, 3, Eigen::ColMajor>;
template <typename T>
using Mat4 = Eigen::Matrix<T, 4, 4, Eigen::ColMajor>;

} // namespace math
} // namespace galaxias
