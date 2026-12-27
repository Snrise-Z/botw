#pragma once

#include <math/seadMatrix.h>

#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actCCAccessor.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/System/VFRValue.h"

namespace uking::action {

class FlyMoveBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(FlyMoveBase, ksys::act::ai::Action)
public:
    explicit FlyMoveBase(const InitArg& arg);
    ~FlyMoveBase() override = default;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    bool isWithinTargetRange();
    bool moveTowardsTarget();
    bool isStuckAgainstObstacle(const sead::Vector3f& dir);

    /// Writes the target position, with the target height offset added to its Y component, to
    /// @a out.
    virtual void getTargetPosWithHeightOffset(sead::Vector3f* out);
    /// Writes the normalised direction from the actor to its target to @a dir and the distance to
    /// the target to @a dist.
    virtual void getDirAndDistToTarget(sead::Vector3f* dir, f32* dist);

    // static_param at offset 0x20
    const float* mSpeed_s{};
    // static_param at offset 0x28
    const float* mRotSpd_s{};
    // static_param at offset 0x30
    const float* mFinRotate_s{};
    // static_param at offset 0x38
    const float* mHorizontalFinRadius_s{};
    // static_param at offset 0x40
    const float* mTargetHeightOffset_s{};
    // static_param at offset 0x48
    const float* mRotRatio_s{};
    // static_param at offset 0x50
    const float* mVerticalFinLength_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    /* 0x60 */ ksys::VFRValue mMoveSpeed;
    /* 0x6c */ ksys::Timer mBlockedTimer{};
    /* 0x78 */ f32 _78{};
    /* 0x7c */ f32 _7c{};
    /* 0x80 */ f32 _80{};
    /// The rotation part of the actor's transform, refreshed on enter.
    /* 0x84 */ sead::Matrix33f mActorRotationMtx;
    /* 0xa8 */ ksys::VFRValue mTurnSpeed;
    /* 0xb4 */ ksys::act::CCAccessor mCCAccessor;
};
KSYS_CHECK_SIZE_NX150(FlyMoveBase, 0xc0);

}  // namespace uking::action
