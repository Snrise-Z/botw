#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>

namespace aal {

/// The description of a sound shape, used to build shapes and shape templates.
class ShapeParam {
public:
    u32 mType;             // 0x00
    sead::Vector3f mVec1;  // 0x04
    sead::Vector3f mVec2;  // 0x10
    sead::Vector3f mVec3;  // 0x1c
    u32 mFlags;            // 0x28
    u16 _2c;               // 0x2c
    u8 _2e;                // 0x2e
};
static_assert(sizeof(ShapeParam) == 0x30, "aal::ShapeParam size mismatch");

}  // namespace aal
