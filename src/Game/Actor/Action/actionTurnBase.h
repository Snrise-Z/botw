#pragma once

#include <math/seadMatrix.h>
#include "Game/Actor/Action/actionActionEx.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class TurnBase : public ActionEx {
    SEAD_RTTI_OVERRIDE(TurnBase, ActionEx)
public:
    explicit TurnBase(const InitArg& arg);
    ~TurnBase() override = default;

    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    virtual void applyPosReduceRatio(f32 ratio);
    virtual void getUpDir(sead::Vector3f* out);
    virtual void getFrontDir(sead::Vector3f* out);
    virtual void adjustTargetDir(sead::Vector3f* target);
    /// Returns whether this action is allowed to finish.
    virtual bool canFinish() const;

    // static_param at offset 0x20
    const float* mRotSpd_s{};
    // static_param at offset 0x28
    const float* mFinRotate_s{};
    // static_param at offset 0x30
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x38
    const float* mBaseRotRatio_s{};
    // static_param at offset 0x40
    const bool* mIsFollowGround_s{};
    // static_param at offset 0x48
    const float* mRotMinSpeedRatio_s{};
    // static_param at offset 0x50
    const bool* mIsChangeable_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};

    /* 0x60 */ ksys::VFRValue mRotationSpeed;
    /* 0x6c */ sead::Matrix33f mRotationMtx;
};
KSYS_CHECK_SIZE_NX150(TurnBase, 0x90);

}  // namespace uking::action
