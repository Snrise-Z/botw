#pragma once

#include <math/seadMathCalcCommon.h>
#include "Game/Actor/AI/aiPreyRoot.h"
#include "Game/Actor/System/actAttentionBinder.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SunazarashiRoot : public PreyRoot {
    SEAD_RTTI_OVERRIDE(SunazarashiRoot, PreyRoot)
public:
    explicit SunazarashiRoot(const InitArg& arg);
    ~SunazarashiRoot() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    class AttentionBinder : public uking::act::AttentionBinder {
    public:
        AttentionBinder() : uking::act::AttentionBinder(ksys::act::AttActionCode::Wakeboard) {}
        ~AttentionBinder() override;
    };

protected:
    void calc_() override;
    bool shouldChangeToReaction() override;
    bool handleMessage_(const ksys::Message& message) override;
    void updateStateTransition() override;
    void changeToNormalOnStateEnd() override;
    void onChildFinished() override;
    void changeToInitialState() override;

    bool isTowingIntoSteepWall();

    // static_param at offset 0x208
    const float* mStunNoiseLevel_s{};
    // static_param at offset 0x210
    const float* mClashSpeed_s{};
    // static_param at offset 0x218
    const float* mClashAngle_s{};
    // static_param at offset 0x220
    const bool* mEnableHangAlways_s{};
    // map_unit_param at offset 0x228
    const bool* mForbidSystemDeleteDistance_m{};
    // aitree_variable at offset 0x230
    sead::Vector3f* mSunazarashiReturnPos_a{};

    /* 0x238 */ AttentionBinder mAttentionBinder;
    /* 0x278 */ bool mStartled{};
    /* 0x279 */ bool mClashSuppressed{};
    /* 0x27c */ f32 mClashCooldown{};
    /* 0x280 */ f32 mPreviousWallAngle = sead::Mathf::pi();
    /* 0x284 */ sead::Vector3f mPendingReturnPos = sead::Vector3f::zero;
    /* 0x290 */ ksys::Timer mReturnPosSampleTimer;
    /* 0x29c */ f32 mReturnToSandTimer{};
    /* 0x2a0 */ f32 mOffSandGraceTime{};
};
KSYS_CHECK_SIZE_NX150(SunazarashiRoot, 0x2a8);

}  // namespace uking::ai
