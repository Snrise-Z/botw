#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"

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

protected:
    friend void changeToHideOrTurnTowardsHidePos(EnemyHide* ai);

    /// Switches to the child that makes the actor look around for a new hide position.
    void changeToLookAround();

    // Members in [0x38, 0x248) are not modelled yet.
    u8 _38[0x248 - 0x38];  // 0x38
                           /// The hide position reserved through EnemyHideMgr.
    /* 0x248 */ sead::Vector3f mHidePos{};
    /// Countdown until the actor stops hiding.
    /* 0x254 */ f32 mHideTimer{};
    /// Duration the actor hides for.
    /* 0x258 */ f32 mHideDuration{};
    /// Countdown until the actor looks around again.
    /* 0x25c */ f32 mLookAroundTimer{};
    // Members in [0x260, 0x268) are not modelled yet.
    u8 _260[0x8];  // 0x260
    // static_param at offset 0x268
    const float* mTurnToHideAngle_s{};
    // static_param at offset 0x270
    const int* mHideTime_s{};
};

}  // namespace uking::ai
