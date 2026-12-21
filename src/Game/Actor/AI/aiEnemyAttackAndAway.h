#pragma once

#include <math/seadMathCalcCommon.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyAttackAndAway : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyAttackAndAway, ksys::act::ai::Ai)
public:
    explicit EnemyAttackAndAway(const InitArg& arg);
    ~EnemyAttackAndAway() override;

    bool isFinished() const override;
    bool isChangeable() const override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Returns whether the target is within %AwayStartDist of the actor.
    bool isTargetWithinAwayStartDist() const {
        const sead::Vector3f pos = mActor->getMtx().getTranslation();
        const f32 dx = pos.x - mTargetPos_d->x;
        const f32 dz = pos.z - mTargetPos_d->z;
        return sead::Mathf::sqrt(dx * dx + dz * dz) <= *mAwayStartDist_s;
    }

    /// Returns whether the nav mesh is clear for %CheckCliffDist along the direction that points
    /// away from the target.
    bool isAwayDirectionClear() const {
        if (!mActor)
            return false;

        sead::Vector3f dir = mActor->getMtx().getTranslation();
        dir -= *mTargetPos_d;
        dir.y = 0.0f;
        dir.normalize();

        return uking::act::checkNavMeshLineOfSightAlongDir(*mCheckCliffDist_s, mActor, dir, nullptr,
                                                           0, nullptr);
    }

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mAwayStartDist_s{};
    // static_param at offset 0x48
    const float* mCheckCliffDist_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
};
KSYS_CHECK_SIZE_NX150(EnemyAttackAndAway, 0x58);

}  // namespace uking::ai
