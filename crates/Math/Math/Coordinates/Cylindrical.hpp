#pragma once

#include "Math/Scalar.hpp"
#include <ostream>
namespace Ivy::M
{

template <Scalar T = float> struct Cylindrical
{
    T RadialDistance;
    T Angle;
    T Height;

    Cylindrical(T mag, T angle, T height) : RadialDistance(mag), Angle(angle), Height(height) {}
    friend std::ostream& operator<<(std::ostream& os, const Cylindrical& cylindrical)
    {
        os << "(" << cylindrical.RadialDistance << ", " << Deg(cylindrical.Angle) << "°, "
           << cylindrical.Height << ")";
        return os;
    }
};
} // namespace Ivy::M
