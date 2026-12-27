#pragma once

#include <prim/seadSafeString.h>
#include "Game/Actor/System/actMessageSenderDisableWeakPoint.h"
#include "Game/Actor/System/actMessageSenderEnableWeakPoint.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::phys {
class RigidBody;
}

namespace uking::act {

class GiantPartBoneControl;

/// Coordinates the guard animation and the weak point's target body.
class GiantGuardWeakPointPart {
public:
    explicit GiantGuardWeakPointPart(ksys::act::Actor* actor);
    ~GiantGuardWeakPointPart();

private:
    enum class Phase : s32 { Idle, Start, Loop, End };

    /* 0x00 */ ksys::act::Actor* mActor;
    /* 0x08 */ s32 mTargetBone;
    /* 0x0c */ Phase mPhase;
    /* 0x10 */ sead::SafeString mGuardStartAS;
    /* 0x20 */ sead::SafeString mGuardLoopAS;
    /* 0x30 */ sead::SafeString mGuardEndAS;
    /* 0x40 */ MessageSenderDisableWeakPoint mDisableWeakPoint;
    /* 0x58 */ MessageSenderEnableWeakPoint mEnableWeakPoint;
    /* 0x70 */ ksys::phys::RigidBody* mGuardTarget;
    /// Borrowed from the shared GiantPartBoneUnit, not a pointer to the unit itself.
    /* 0x78 */ GiantPartBoneControl* mBoneControl;
};
KSYS_CHECK_SIZE_NX150(GiantGuardWeakPointPart, 0x80);

}  // namespace uking::act
