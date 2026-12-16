#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

template <typename T>
class Ray {
public:
    Ray() : mStart(T::zero), mDirection(T::ex) {}

    T getPoint(f32 t) const { return mStart + mDirection * t; }

    T mStart;
    T mDirection;
};

}  // namespace sead
