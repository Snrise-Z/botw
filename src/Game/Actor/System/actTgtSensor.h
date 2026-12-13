#pragma once

#include <container/seadListImpl.h>
#include "Game/Actor/System/actTgtHitFilter.h"
#include "KingSystem/ActorSystem/actPhysicsUserTag.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// The user tag attached to a target's hit detection rigid body. It keeps a list of hit filters
/// that can veto hits and records the hits it has seen.
class TgtSensor : public ksys::act::PhysicsUserTag {
    SEAD_RTTI_OVERRIDE(TgtSensor, ksys::act::PhysicsUserTag)
public:
    explicit TgtSensor(ksys::act::Actor* actor);
    ~TgtSensor() override;

    /// Bit mask of the attack types the target accepts.
    /* 0x18 */ u32 mAttackTypeMask = 0xf01f0000;
    /* 0x1c */ u16 _1c = 0;
    /* 0x20 */ sead::ListNode mHitFilters;
    /* 0x30 */ s32 mNumHitFilters = 0;
    /* 0x34 */ u32 _34 = 0;
    /* 0x38 */ u8 mField38 = 0;
    /* 0x39 */ u8 _39[0xb]{};
    /* 0x44 */ u32 mField44 = 0;
    /* 0x48 */ u8 _48[8]{};
};
KSYS_CHECK_SIZE_NX150(TgtSensor, 0x50);

}  // namespace uking::act
