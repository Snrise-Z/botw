#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class AnimalBattleMoveLeave : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(AnimalBattleMoveLeave, ksys::act::ai::Ai)
public:
    explicit AnimalBattleMoveLeave(const InitArg& arg);
    ~AnimalBattleMoveLeave() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Picks the position on the nav mesh the animal should leave to, falling back to the target
    /// position when nothing reachable is found.
    sead::Vector3f findReachableLeavePos();

    /// Switches to the "旋回" child (making the animal circle around the target) and picks a leave
    /// position behind the animal.
    void changeToCircling();

    // static_param at offset 0x38
    const float* mCheckForwardDist_s{};
    // dynamic_param at offset 0x40
    sead::Vector3f* mTargetPos_d{};
    /// While it is counting down, the current leave position is kept instead of being searched for
    /// again.
    /* 0x48 */ ksys::Timer mLeavePosTimer{};
    /* 0x54 */ sead::Vector3f mLeavePos;
    /// While it is counting down, the animal keeps moving instead of circling around the target.
    /* 0x60 */ ksys::Timer mCirclingTimer{};
    /// How many times the animal already switched to circling, used to give up after 3 attempts.
    /* 0x6c */ s32 mCirclingCount{};
};

KSYS_CHECK_SIZE_NX150(AnimalBattleMoveLeave, 0x70);

}  // namespace uking::ai
