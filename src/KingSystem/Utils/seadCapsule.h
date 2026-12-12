#pragma once

#include <basis/seadTypes.h>
#include <math/seadVectorFwd.h>

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

template <typename T>
class Capsule {
public:
    Capsule() = default;
    Capsule(const T& p0, const T& p1, f32 radius) : p0(p0), p1(p1), radius(radius) {}

    T p0;
    T p1;
    f32 radius;
};

using Capsule3f = Capsule<Vector3f>;

}  // namespace sead
