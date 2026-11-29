#pragma once
#include "Diagnostics/Log.hpp"
#include <bitset>
namespace Ivy::ECS
{

template <typename T> struct Component : T
{
};

static constexpr int MaxComponentTypes = 64;

inline unsigned int NextComponentId()
{
    static unsigned int counter = 0;
    D::Log::Assert(counter < MaxComponentTypes, "Too many component types");
    return counter++;
}

template <typename T> inline unsigned int ComponentId()
{
    static const unsigned int id = NextComponentId();
    return id;
}

using Signature = std::bitset<MaxComponentTypes>;

template <typename... Args> Signature MakeSignature()
{
    static const Signature signature = []
    {
        Signature result;
        (result.set(ComponentId<Args>()), ...);
        return result;
    }();

    return signature;
}
} // namespace Ivy::ECS
