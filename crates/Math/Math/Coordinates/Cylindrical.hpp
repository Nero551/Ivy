#pragma once

#include "Math/Scalar.hpp"
namespace Ivy::M
{

template <Scalar T = float> struct Cylindrical
{
    T Angle;
    T Height;
    T Magnitude;

    Cylindrical(T angle, T height, T mag) : Angle(angle), Height(height), Magnitude(mag) {}
};
} // namespace Ivy::M
