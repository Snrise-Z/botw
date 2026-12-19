#pragma once

#include <math/seadMatrix.h>
#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class DamageTurnByWeakPoint : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(DamageTurnByWeakPoint, ksys::act::ai::Action)
public:
    explicit DamageTurnByWeakPoint(const InitArg& arg);
    ~DamageTurnByWeakPoint() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Rotates the actor towards the weak point that was saved on enter.
    void turnTowardsWeakPoint();

    // static_param at offset 0x20
    const float* mTurnSpeed_s{};
    // static_param at offset 0x28
    const float* mPosReduceRatio_s{};
    // static_param at offset 0x30
    const float* mAngReduceRatio_s{};
    // static_param at offset 0x38
    sead::SafeString mASName_s{};
    // 0x48: position of the weak point, read from the enemy's interest target on enter.
    sead::Vector3f mWeakPointPos = sead::Vector3f::zero;
    // 0x54: rotation matrix rotated towards the weak point.
    sead::Matrix33f mRotationMtx;
};
KSYS_CHECK_SIZE_NX150(DamageTurnByWeakPoint, 0x78);

}  // namespace uking::action
