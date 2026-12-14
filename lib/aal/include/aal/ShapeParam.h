#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace aal {

/// The description of a sound shape, used to build shapes and shape templates.
class ShapeParam {
public:
    ShapeParam()
        : mType(0), mVec1(sead::Vector3f::zero), mVec2(sead::Vector3f::zero),
          mVec3(sead::Vector3f::zero), mFlags(0), mFlagBits(0x101), mFlag3(false) {}

    u32 mType;             // 0x00
    sead::Vector3f mVec1;  // 0x04
    sead::Vector3f mVec2;  // 0x10
    sead::Vector3f mVec3;  // 0x1c
    u32 mFlags;            // 0x28
    union {
        u16 mFlagBits;  // 0x2c (mFlag1 in the low byte, mFlag2 in the high byte)
        struct {
            bool mFlag1;  // 0x2c
            bool mFlag2;  // 0x2d
        };
    };
    bool mFlag3;  // 0x2e
};
static_assert(sizeof(ShapeParam) == 0x30, "aal::ShapeParam size mismatch");

}  // namespace aal
