#pragma once

#include "Diagnostics/Log.hpp"
#include "Math/Common/Logarithms.hpp"
#include "Math/Functions/Differentiation.hpp"
#include "Math/Functions/Function.hpp"
#include "Math/Functions/Integration.hpp"
#include "Math/Scalar.hpp"
#include "Math/Set.hpp"
#include "Math/Traits.hpp"
#include "Math/Vector/Vectors.hpp"
#include <array>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <ostream>
#include <string>
#include <utility>
namespace Ivy::M
{
}; // namespace Ivy::M

namespace Sketch
{
//TODO: If converting a general Quaternion to a rotation quaternion proves \
// expensive in a hot path, introduce a specialized RotQuaternion (RQuaternion) \
// type and explicit conversion between the two. it will just be a unit quaternion with half angle representation.

//TODO: rethink the render pipeline (look at bevy's render graph. bevy is pretty nice)
// TODO: need particle system (cpu particle & gpu particle(compute shaders))
// TODO: first thing i should do after physics is compute shaders and SSBO, actually finish LearnOpenGL.
//TODO: use a DAG to represent render pipeline, dependencies between render passes just like system.
// TODO: frame graphs

//TODO: all this time i been thinking how to make cpu side more automatic for graphics. \
//i should be thinking about how to make cpu -> gpu pipeline easier to MODIFY and use. not make gpu/shaders as automatic as possible.

// TODO: setup custom clang-tidy module/ check (IvyTidy)
//TODO: new performance bottleneck: renderer. use gpu rendering, compute shaders

//TODO: Utilities crate needs a nice cleaning. especially data structures. they are packed with all kinds of unnecessary edge case handling.
//TODO: i need to formally define convergence and divergence & limits (numerically ofc).
//
// TODO: automatic differentiation via dual numbers.
//
//? as for thread safety. i think that should be Integrald into the engine/ecs itself.
//? think about deferred structural changes. for example, AddEntity() checks if any threads are reading, if yes. defer the change till after.

//TODO: cool names for my stuff. ex: "Flow" for physics library. "Bloom" for graphics library, "Curl" for math library, etc.

using namespace Ivy;

template <unsigned int... Dimensions> struct Tensor
{
    static constexpr unsigned int Order = sizeof...(Dimensions);
    static constexpr unsigned int Size = (Dimensions * ...);

    constexpr Tensor() = default;
    constexpr explicit Tensor(float all)
    {
        m_Data.fill(all);
    }

    template <typename... Numbers>
    requires(sizeof...(Numbers) == Size && (std::convertible_to<Numbers, float> && ...))
    constexpr Tensor(Numbers... numbers) : m_Data{static_cast<float>(numbers)...}
    {
    }

    template <std::unsigned_integral... Indices>
    constexpr float& operator()(Indices... indices) requires(sizeof...(Indices) == Order)
    {
        std::array<unsigned int, Order> indexArray{static_cast<unsigned int>(indices)...};
        unsigned int flatIndex = 0;
        for (unsigned int i = 0; i < Order; ++i)
        {
            flatIndex += indexArray[i] * Strides[i];
        }

        return m_Data[flatIndex];
    }

    friend std::ostream& operator<<(std::ostream& os, const Tensor& tensor)
    {
        Print(os, tensor, {Dimensions...}, 0, 0, 0);
        return os;
    }

  private:
    std::array<float, Size> m_Data{0};

    static constexpr std::array<unsigned int, Order> GetStrides()
    {
        constexpr std::array<unsigned int, Order> dimensions = {Dimensions...};
        std::array<unsigned int, Order> strides{};
        unsigned int stride = 1;

        for (int i = Order - 1; i >= 0; --i)
        {
            strides[i] = stride;
            stride *= dimensions[i];
        }

        return strides;
    }

    static constexpr std::array<unsigned int, Order> Strides = GetStrides();

    static void Print(std::ostream& os, const Tensor& tensor,
        const std::array<unsigned int, Order>& dimensions, unsigned int dimension, unsigned int flatIndex,
        const unsigned int indent)
    {
        os << std::string(indent, ' ') << "[\n";

        if (dimension == Order - 1)
        {
            for (unsigned int i = 0; i < dimensions[dimension]; ++i)
            {
                os << std::string(indent + 4, ' ') << tensor.m_Data[flatIndex + i];

                if (i + 1 < dimensions[dimension])
                {
                    os << ' ';
                }
            }

            os << '\n';
        }
        else
        {
            for (unsigned int i = 0; i < dimensions[dimension]; ++i)
            {
                Print(os, tensor, dimensions, dimension + 1, flatIndex + i * tensor.Strides[dimension],
                    indent + 4);
            }
        }

        os << std::string(indent, ' ') << ']';

        if (dimension != 0)
        {
            os << '\n';
        }
    }
};

template <M::Scalar T> struct Dual
{
    T Real{0};
    T Epsilon{0};

    constexpr Dual() = default;

    constexpr explicit Dual(T all) : Real(all), Epsilon(all) {}

    constexpr Dual(T real, T epsilon) : Real(real), Epsilon(epsilon) {}

    constexpr Dual operator+(const Dual& other)
    {
        return {Real + other.Real, Epsilon + other.Epsilon};
    }

    constexpr Dual operator-(const Dual& other)
    {
        return {Real - other.Real, Epsilon - other.Epsilon};
    }

    constexpr Dual operator*(const Dual& other)
    {
        return {Real * other.Real, (Real * other.Epsilon) + (Epsilon * other.Real)};
    }

    constexpr Dual Conjugate()
    {
        return {Real, -Epsilon};
    }

    constexpr T MagnitudeSquared()
    {
        return Real * Real;
    }

    constexpr T Magnitude()
    {
        return std::abs(Real);
    }

    constexpr Dual Inverse()
    {
        D::Log::Assert(Real == 0, "[Dual] An Inverse Exists Only If Real Part a != 0");
        return Conjugate() / MagnitudeSquared();
    }
};

template <M::Scalar In, typename Out> Out Summation(const M::Function<Out, In>& f, In start, In end)
{
    Out result{};
    for (In i = start; i <= end; ++i)
    {
        result += f(i);
    }
    return result;
};

template <M::Scalar In, typename Out> Out Product(const M::Function<Out, In>& f, In start, In end)
{
    Out result{};
    for (In i = start; i <= end; ++i)
    {
        result *= f(i);
    }
    return result;
};

template <unsigned int K, unsigned int Component, M::Scalar T = float> struct KVector
{

  private:
    std::array<std::array<T, Component>, K> m_Data{};
};

template <unsigned int Component, M::Scalar T> struct KVector<1, Component, T>
{
};

template <unsigned int Component, M::Scalar T> using Bivector = KVector<2, Component, T>;

static M::Set<unsigned int> N = [](unsigned int x) { return true; };
static M::Set<int> Z = [](int x) { return true; };
static M::Set<float> R = [](float x) { return true; };

template <M::Scalar O, M::Scalar... Is>
M::Function<O, O> LineIntegral(const M::Function<O, Is...>& f,
    const M::Function<M::Vector<sizeof...(Is), O>, O>& c, O lowerBound, O dx = 0.001f,
    M::IntegrationMethod method = M::IntegrationMethod::Midpoint)
{
    auto cprime = M::Derivative(c, dx);
    M::Function<O, O> eval = [f, c, cprime](O t)
    {
        return [f, c, t, cprime]<size_t... Indices>(std::index_sequence<Indices...>)
        { return f(c(t)(Indices)...) * (cprime(t)).Magnitude(); }(std::index_sequence_for<Is...>{});
    };

    return M::Integral(eval, lowerBound, dx, method);
}

template <M::IsVector O, M::Scalar... Is>
M::Function<M::ScalarType<O>, M::ScalarType<O>> LineIntegral(const M::Function<O, Is...>& f,
    const M::Function<M::Vector<sizeof...(Is), M::ScalarType<O>>, M::ScalarType<O>>& r,
    M::ScalarType<O> lowerBound, M::ScalarType<O> dx = 0.001f,
    M::IntegrationMethod method = M::IntegrationMethod::Midpoint)
{
    auto rprime = M::Derivative(r, dx);
    M::Function<M::ScalarType<O>, M::ScalarType<O>> eval = [f, r, rprime](M::ScalarType<O> t)
    {
        return [f, r, t, rprime]<size_t... Indices>(std::index_sequence<Indices...>)
        { return f(r(t)(Indices)...).Dot(rprime(t)); }(std::index_sequence_for<Is...>{});
    };

    return M::Integral(eval, lowerBound, dx, method);
}

template <typename O, M::Scalar A, M::Scalar B>
M::Function<O, A, B> DoubleIntegral(const M::Function<O, A, B>& f, A xLowerBound, B yUpperBound,
    A dx = 0.001f, B dy = 0.0001f, M::IntegrationMethod method = M::IntegrationMethod::Midpoint)
{

    return [f, xLowerBound, yUpperBound, dx, dy, method](A x, A y)
    {
        return M::Integral(M::Function<O, B>{[f, xLowerBound, yUpperBound, dx, dy, method, x](float y)
                               {
                                   return M::Integral(M::Function<O, A>{[f, y](float x) { return f(x, y); }},
                                       xLowerBound, dx, method)(x);
                               }},
            yUpperBound, dy, method)(y);
    };
}

template <typename O, M::Scalar A, M::Scalar B>
M::Function<O, A, B> DoubleIntegral(const M::Function<O, A, B>& f, const M::Function<A, B>& xLowerBound,
    B yUpperBound, A dx = 0.001f, B dy = 0.0001f,
    M::IntegrationMethod method = M::IntegrationMethod::Midpoint)
{

    return [f, xLowerBound, yUpperBound, dx, dy, method](A x, A y)
    {
        return M::Integral(M::Function<O, B>{[f, xLowerBound, yUpperBound, dx, dy, method, x](float y)
                               {
                                   return M::Integral(M::Function<O, A>{[f, y](float x) { return f(x, y); }},
                                       xLowerBound(y), dx, method)(x);
                               }},
            yUpperBound, dy, method)(y);
    };
}

inline void Test()
{
    //TODO: rework vectors to support future k-vectors (watch zero to geo)
    //TODO: currently partial derivative only supports multi float inputs, no vector, quaternion, etc. do that.
    //
    M::Function<M::Vector<2>, float, float> f = [](float x, float y) { return M::Vector<2>{1, 2}; };
    M::Function<M::Vector<2>, float> c = [](float t)
    { return M::Vector<2>{3 * std::cos(t), 3 * std::sin(t)}; };

    M::Function<float, float, float> h = [](float x, float y) { return x * x + y; };
    D::Log::Info(h(c(5).x, c(5).y) - h(c(0).x, c(0).y));
    D::Log::Info(LineIntegral(M::Gradient(h), c, 0)(5));
    M::Function<float, float, float> d = [](float x, float y) { return x * y * y; };

    D::Log::Info(DoubleIntegral(d, 0.0f, 0.0f)(2.0f, 1.0f));
}

} // namespace Sketch
