#pragma once

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/AI/aiUtil.h"
#include "Game/Actor/Player/actPlayerBase.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class LynelThreeBreathAttack : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelThreeBreathAttack, ksys::act::ai::Ai)
public:
    explicit LynelThreeBreathAttack(const InitArg& arg);
    ~LynelThreeBreathAttack() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    /// @return the distance between the actor and the target position. Only the horizontal
    /// distance is measured when IsCheckXZ is set.
    f32 getDistanceToTargetPos() const {
        const bool is_check_xz = *mIsCheckXZ_s;
        const sead::Vector3f actor_pos = mActor->getMtx().getTranslation();
        const sead::Vector3f& target_pos = *mTargetPos_d;

        if (is_check_xz) {
            const f32 dx = actor_pos.x - target_pos.x;
            const f32 dz = actor_pos.z - target_pos.z;
            return sead::Mathf::sqrt(dx * dx + dz * dz);
        }

        const f32 dx = actor_pos.x - target_pos.x;
        const f32 dy = actor_pos.y - target_pos.y;
        const f32 dz = actor_pos.z - target_pos.z;
        return sead::Mathf::sqrt(dx * dx + dy * dy + dz * dz);
    }

    /// @return whether the actor's enemy target is taking large damage.
    bool isTargetTakingLargeDamage() const {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(getEnemyTargetLinkOrEmpty(mActor), &accessor);
        return uking::act::PlayerBase::isLargeDamageActive(accessor);
    }

    // static_param at offset 0x38
    const float* mNearRange_s{};
    // static_param at offset 0x40
    const float* mFarRange_s{};
    // static_param at offset 0x48
    const bool* mIsCheckXZ_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
};

}  // namespace uking::ai
