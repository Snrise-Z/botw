#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Information about the actor an enemy is currently targeting.
struct TargetInfo {
    /* 0x00 */ u8 _0[8];
    /// Link to the targeted actor.
    /* 0x08 */ ksys::act::BaseProcLink mTargetLink;
    /* 0x18 */ sead::Vector3f mPosition;
    /* 0x24 */ sead::Matrix34f mMtx;
    /* 0x54 */ sead::Vector3f mTargetPosition;
    /* 0x60 */ u8 _60[0x1c];
    /// How the target was acquired.
    /* 0x7c */ s32 mState;
    /* 0x80 */ u8 _80[0x20];
};
KSYS_CHECK_SIZE_NX150(TargetInfo, 0xa0);

}  // namespace uking::act
