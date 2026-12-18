#pragma once

#include <math/seadVector.h>

#include "Game/EnemyHideMgr.h"
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {
class NavSearchControl;
}

namespace uking::ai {

class EnemyHide : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(EnemyHide, ksys::act::ai::Ai)
public:
    explicit EnemyHide(const InitArg& arg);
    ~EnemyHide() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool isChangeable() const override;

protected:
    friend void changeToHideOrTurnTowardsHidePos(EnemyHide* ai);

    void calc_() override;

    /// Collects free hide positions around the actor and stores them in mHidePositions.
    /// @return 2 if any position was found, -1 if the actor has no hide links, 0 otherwise.
    s32 collectFreeHidePositions();

    /// Switches to the child that makes the actor look around for a new hide position.
    void changeToLookAround();

    // 0x38
    EnemyHideMgr::HidePointList mHidePositions;
    /// The hide position reserved through EnemyHideMgr.
    // 0x248
    sead::Vector3f mHidePos{0.0f, 0.0f, 0.0f};
    /// Counts down while the actor is hiding; when it elapses the hide goal is re-issued.
    // 0x254
    ksys::Timer mTimer{0.0f, 0.0f, -1.0f};
    // dynamic_param at offset 0x260
    sead::Vector3f* mTargetPos_d{};
    // static_param at offset 0x268
    const float* mTurnToHideAngle_s{};
    // static_param at offset 0x270
    const int* mHideTime_s{};
    // 0x278
    uking::act::NavSearchControl* mSearchControl{};
};
KSYS_CHECK_SIZE_NX150(EnemyHide, 0x280);

/// Reserves the nav mesh character's current position as the hide position and makes the actor
/// hide there or turn towards it. Falls back to changeToLookAround if nothing could be reserved.
void changeToHideOrTurnTowardsHidePos(EnemyHide* ai);

/// Stores the positions of the hide points linked to @a actor in @a list.
/// @return whether at least one position was stored.
bool collectEnemyHideLinkPos(ksys::act::Actor* actor, EnemyHideMgr::HidePointList* list);

}  // namespace uking::ai
