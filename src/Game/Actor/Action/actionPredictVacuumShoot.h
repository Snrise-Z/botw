#pragma once

#include "Game/Actor/actVacuumShoot.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/Utils/Types.h"

namespace uking::action {

class PredictVacuumShoot : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(PredictVacuumShoot, ksys::act::ai::Action)
public:
    explicit PredictVacuumShoot(const InitArg& arg);
    ~PredictVacuumShoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void applyPosReduceRatio();

    /// Fires the actor parts held by the vacuum shoot state at @a target_pos.
    /// The body (0x71001b4494) has not been decompiled yet; only its signature is known.
    virtual void shootVacuumedParts(const sead::Vector3f& target_pos);

    // static_param at offset 0x20
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x28
    const float* mAngReduceRatio_s{};
    // static_param at offset 0x30
    const float* mRotSpd_s{};
    // static_param at offset 0x38
    const bool* mIsReuseBullet_s{};
    // static_param at offset 0x40
    sead::SafeString mASName_s{};
    // 0x50: fields that have not been decompiled yet.
    u8 _50[0x78 - 0x50];  // 0x50
    // 0x78: state of the vacuum shoot helper (see uking::act::VacuumShoot).
    u8 mShootStorage[0x120 - 0x78];  // 0x78
    // 0x120: whether a shoot event has produced a target position.
    bool mHasTargetPos;
    // 0x121: whether a hold event produced a target position.
    bool mHasHoldTargetPos;
    // 0x124
    sead::Vector3f mTargetPos;
};
KSYS_CHECK_SIZE_NX150(PredictVacuumShoot, 0x130);

}  // namespace uking::action
