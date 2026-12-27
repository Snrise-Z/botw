#pragma once

#include <basis/seadTypes.h>
#include <math/seadMathCalcCommon.h>
#include <math/seadMatrix.h>

namespace uking::act {

/// A yaw index returned by the player's facing helpers. The original hands it back through a
/// hidden return slot, so the copy constructor is user-provided to keep the type an aggregate.
struct YawIdx {
    YawIdx() = default;
    YawIdx(const YawIdx& other) : value(other.value) {}
    operator u32() const { return value; }

    u32 value{};
};

/// Equivalent to makeRIdx(0, yaw, 0). This SDK's makeRIdx cannot be instantiated because it
/// default-initialises const arrays. Pitch and roll both use the zero entry of the angle table.
inline void makeYawMatrix(sead::Matrix33f& m, u32 yaw) {
    f32 sin_zero, cos_zero, sin_yaw, cos_yaw;
    sead::Mathf::sinCosIdx(&sin_zero, &cos_zero, 0);
    sead::Mathf::sinCosIdx(&sin_yaw, &cos_yaw, yaw);
    m.m[0][0] = cos_yaw * cos_zero;
    m.m[1][0] = cos_yaw * sin_zero;
    m.m[2][0] = -sin_yaw;
    m.m[0][1] = sin_zero * sin_yaw * cos_zero - cos_zero * sin_zero;
    m.m[1][1] = sin_zero * sin_yaw * sin_zero + cos_zero * cos_zero;
    m.m[2][1] = sin_zero * cos_yaw;
    m.m[0][2] = cos_zero * cos_zero * sin_yaw + sin_zero * sin_zero;
    m.m[1][2] = cos_zero * sin_zero * sin_yaw - sin_zero * cos_zero;
    m.m[2][2] = cos_zero * cos_yaw;
}

}  // namespace uking::act
