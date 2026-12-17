#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/Utils/Types.h"

namespace nn::g3d {

/// Partial model of a g3d bounding sphere. The centre is stored in the first four lanes so that
/// the distance between two spheres can be computed with vector arithmetic.
struct Sphere {
    f32 x;        // 0x00
    f32 y;        // 0x04
    f32 z;        // 0x08
    f32 _0c;      // 0x0c
    f32 mRadius;  // 0x10
    u8 _14[0xc];  // 0x14

    /// Stores the smallest sphere that encloses both \a lhs and \a rhs in this sphere.
    void Merge(const Sphere& lhs, const Sphere& rhs);
};
KSYS_CHECK_SIZE_NX150(Sphere, 0x20);

}  // namespace nn::g3d
