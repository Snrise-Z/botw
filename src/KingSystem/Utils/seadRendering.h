#pragma once

#include <basis/seadTypes.h>
#include <math/seadVectorFwd.h>

// Declarations for sead types that are used by the game but are missing from the pinned
// sead submodule. Keep them here until sead gains them upstream.

namespace sead {

class PrimitiveDrawer;
class Color4f;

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

namespace Rendering {

template <typename Shape, typename Color>
void draw(PrimitiveDrawer* drawer, const Shape& shape, const Color& color);

}  // namespace Rendering

}  // namespace sead
