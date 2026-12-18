#pragma once

#include <math/seadVector.h>

#include "Game/Actor/actActorTimer.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class EnemyMoveToGround : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyMoveToGround, ksys::act::ai::Ai)
public:
    explicit EnemyMoveToGround(const InitArg& arg);
    ~EnemyMoveToGround() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    friend bool updateNavGoalNearEnemyTarget(EnemyMoveToGround* ai);

    void calc_() override;

private:
    /// Switches to the "target found" child, targeting mTargetPos.
    void changeToFoundChild();
    /// Switches to the "target not found" child, targeting the enemy target position.
    void changeToNotFoundChild();
    /// Clears the nav mesh search result.
    void clearNavSearchResult();
    /// Restarts the retry timer using RetryTime.
    void resetRetryTimer();

    // static_param at offset 0x38
    const int* mRetryTime_s{};
    // static_param at offset 0x40
    const float* mAreaThreshold_s{};
    // static_param at offset 0x48
    const float* mSearchRadius_s{};
    // 0x50
    s32 mState{};
    // 0x58
    ActorTimer mTimer;
    // 0x70
    sead::Vector3f mTargetPos;
};
KSYS_CHECK_SIZE_NX150(EnemyMoveToGround, 0x80);

/// Updates the nav goal to a position near the enemy target.
/// The body (0x710039a2b8) has not been decompiled yet; only its signature is known.
bool updateNavGoalNearEnemyTarget(EnemyMoveToGround* ai);

}  // namespace uking::ai
