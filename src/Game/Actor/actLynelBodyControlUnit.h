#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/actAITreeVariableBase.h"
#include "Game/Actor/actBoneChainBoneHandle.h"
#include "KingSystem/ActorSystem/actBoneHandle.h"

namespace uking::act {

/// Owned by LynelRoot. The stand chain and the spine correction have separate bindings.
class LynelBodyControlUnit : public AITreeVariableBase {
    SEAD_RTTI_OVERRIDE(LynelBodyControlUnit, AITreeVariableBase)

public:
    ~LynelBodyControlUnit() override;

    void unbindBoneHandles(ksys::act::Actor* actor);
    void updateBodyRotation(ksys::act::Actor* actor);

private:
    LynelBodyControlUnit();

    /* 0x08 */ sead::BitFlag8 mFlags{};
    /* 0x0c */ f32 mTargetStandWeight = 0.0f;
    /* 0x10 */ f32 mBoneStandAddRatio = 0.14f;
    /* 0x18 */ BoneChainBoneHandle mStandBone;
    /* 0xf0 */ sead::Vector3f mUp{0.0f, 1.0f, 0.0f};
    /* 0x100 */ ksys::act::BoneHandle mSpineBone;
    /* 0x1a8 */ f32 mCorrectAngleMax = sead::Mathf::pi();
};
KSYS_CHECK_SIZE_NX150(LynelBodyControlUnit, 0x1b0);

}  // namespace uking::act
