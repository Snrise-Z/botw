#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class KokkoMove : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(KokkoMove, ksys::act::ai::Action)
public:
    explicit KokkoMove(const InitArg& arg);
    ~KokkoMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    virtual bool isJump() const { return false; }

protected:
    void calc_() override;

    // static_param at offset 0x20
    const float* mSpeed_s{};
    // static_param at offset 0x28
    const float* mAngularSpeed_s{};
    // static_param at offset 0x30
    const float* mNavMeshGoalDistanceTolerance_s{};
    // static_param at offset 0x38
    const bool* mIsIgnoreSameAS_s{};
    // static_param at offset 0x40
    const bool* mIsCancelRequestedPathFirst_s{};
    // static_param at offset 0x48
    const bool* mIsChangeable_s{};
    // static_param at offset 0x50
    const bool* mAvoidPlayer_s{};
    // static_param at offset 0x58
    const bool* mUseLocalSteering_s{};
    // static_param at offset 0x60
    sead::SafeString mASName_s{};
    // dynamic_param at offset 0x70
    sead::Vector3f* mTargetPos_d{};
    // 0x78: timer updated by KokkoMove::calc_ while steering
    ksys::Timer mTurnTimer{};
    // 0x84: timer armed by KokkoMove::enter_ when isJump() is true, so calc_ steers directly
    // towards mTargetPos_d
    ksys::Timer mDirectMoveTimer{};
    // 0x90: set by KokkoMove::enter_ to skip the first calc_
    bool mSkipFirstCalc{};
};

}  // namespace uking::action
