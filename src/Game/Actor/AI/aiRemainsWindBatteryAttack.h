#pragma once

#include <container/seadSafeArray.h>
#include <gsys/gsysModelAccessKey.h>
#include <math/seadVector.h>
#include "Game/Actor/AI/aiGuardianCommonBeamAttack.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::ai {

class RemainsWindBatteryAttack;

/// Moves the attack into its aiming state, changing to the "照準準備" child when
/// @a is_aim_preparation is set and to "照準" otherwise. The body (0x710054cfb0) has not been
/// decompiled yet; only its signature is known.
void changeToAimState(RemainsWindBatteryAttack* self, bool is_aim_preparation);

class RemainsWindBatteryAttack : public GuardianCommonBeamAttack {
    SEAD_RTTI_OVERRIDE(RemainsWindBatteryAttack, GuardianCommonBeamAttack)
public:
    explicit RemainsWindBatteryAttack(const InitArg& arg);
    ~RemainsWindBatteryAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

    friend void changeToAimState(RemainsWindBatteryAttack* self, bool is_aim_preparation);

protected:
    /// Returns the index of the first beam link whose actor is sleeping, or -1 if there is none.
    s32 findFirstSleepingLinkIndex();

    /// Points the beam of the first sleeping link at the target position.
    /// @return whether the beam actor was acquired and updated.
    bool aimBeamAtTarget();

    // 0x38
    sead::SafeArray<ksys::act::BaseProcLink, 5> mBeamProcLinks;
    // 0x88
    gsys::BoneAccessKeyEx mBoneHandle;
    // dynamic_param at offset 0xc0
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(RemainsWindBatteryAttack, 0xc8);

}  // namespace uking::ai
