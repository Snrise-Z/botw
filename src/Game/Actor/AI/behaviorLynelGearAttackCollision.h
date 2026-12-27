#pragma once

#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class LynelGearAttackCollision : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(LynelGearAttackCollision, ksys::act::ai::Behavior)
public:
    explicit LynelGearAttackCollision(const InitArg& arg);
    ~LynelGearAttackCollision() override;

    bool init_(sead::Heap* heap) override;
    void enter() override;
    void calc() override;
    void leave() override;
    void loadParams() override;

private:
    /* 0x28 */ const s32* mAttackIntensity{};
    /* 0x30 */ const f32* mDamageScaleGear[5]{};
    /* 0x58 */ const bool* mIsGuardPierce{};
    /* 0x60 */ const bool* mIsForceGuardBreak{};
    /* 0x68 */ const bool* mIsInvinciblePierce{};
    /* 0x70 */ sead::SafeString mAttackRigidName;
    /* 0x80 */ ksys::Timer mActivationDelay;
    /* 0x8c */ u32 mLastGear = 0;
    /* 0x90 */ sead::BitFlag8 mFlags{};
};
KSYS_CHECK_SIZE_NX150(LynelGearAttackCollision, 0x98);

}  // namespace uking::behavior
