#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class LynelNavMoveNoStop : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelNavMoveNoStop, ksys::act::ai::Ai)
public:
    explicit LynelNavMoveNoStop(const InitArg& arg);
    ~LynelNavMoveNoStop() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    virtual void startMove();
    virtual bool canStop() const;

    void resetNavSearch();
    bool hasNavPath() const;
    bool hasNavSearchFailed() const;
    void setGoalFromParams();
    void updateChildTargetPos();
    bool isTargetWithinReach() const;
    void changeToGoStraight();
    void changeToMove();
    bool isFacingMoveDir() const;
    void refreshNavGoalOnInterval();

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mReachTargetArea_s{};
    // static_param at offset 0x48
    const float* mRepathTime_s{};
    // static_param at offset 0x50
    const float* mTooFarDist_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    ksys::Timer mRepathTimer;
};
KSYS_CHECK_SIZE_NX150(LynelNavMoveNoStop, 0x70);

}  // namespace uking::ai
