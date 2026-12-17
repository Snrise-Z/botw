#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class PreyLookAtTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(PreyLookAtTarget, ksys::act::ai::Ai)
public:
    explicit PreyLookAtTarget(const InitArg& arg);
    ~PreyLookAtTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    // static_param at offset 0x38
    const float* mLimitAngle_s{};
    // static_param at offset 0x40
    const bool* mIsUpdateViewPos_s{};
    // dynamic_param at offset 0x48
    sead::Vector3f* mTargetPos_d{};

    /// World-space position the actor should look at, derived from mTargetPos_d in enter_.
    /* 0x50 */ sead::Vector3f mLookAtPos;
    /// Whether the awareness event flag was set before enter_ and has to be restored on leave_.
    /* 0x5c */ bool mRestoreAwarenessEventFlag{};
};
KSYS_CHECK_SIZE_NX150(PreyLookAtTarget, 0x60);

}  // namespace uking::ai
