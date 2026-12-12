#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class Actor;

class BoneControlEyeball {
public:
    explicit BoneControlEyeball(Actor* actor);

private:
    /* 0x00 */ Actor* mActor;
    /* 0x08 */ sead::Vector3f mVec = sead::Vector3f::zero;
    /* 0x14 */ f32 _14 = 0;
    /* 0x18 */ f32 _18 = 0;
    /* 0x1c */ f32 _1c = 0;
    /* 0x20 */ f32 _20 = 0;
    /* 0x24 */ f32 _24 = 0;
    /* 0x28 */ f32 _28 = 1.0f;
    /* 0x2c */ f32 _2c;
    /* 0x30 */ f32 _30 = 0;
    /* 0x38 */ u64 _38 = 0;
    /* 0x40 */ f32 _40 = 0;
};
KSYS_CHECK_SIZE_NX150(BoneControlEyeball, 0x48);

}  // namespace ksys::act
