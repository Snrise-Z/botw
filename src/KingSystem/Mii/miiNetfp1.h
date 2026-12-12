#pragma once

#include <basis/seadTypes.h>
#include <utility/aglParameter.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::mii {

/// Parameters shared by every Mii face part that describes how an individual part may be
/// translated, rotated or scaled relative to its Mii data value.
class Netfp1 {
public:
    Netfp1();

    struct Slot {
        bool mIsFixed;    // 0x0
        f32 mFixedValue;  // 0x4

        agl::utl::Parameter<f32> mStandard;  // 0x8
        agl::utl::Parameter<f32> mRate;      // 0x28
        agl::utl::Parameter<s32> mClampMin;  // 0x48
        agl::utl::Parameter<s32> mClampMax;  // 0x68
    };

    // FIXME: the first two slots are named "height"/"build" for the body part.
    Slot mTransY;  // 0x0
    Slot mTransX;  // 0x88
    Slot mRotate;  // 0x110
    Slot mScale;   // 0x198
    Slot mAspect;  // 0x220
};
KSYS_CHECK_SIZE_NX150(Netfp1, 0x2a8);

}  // namespace ksys::mii
