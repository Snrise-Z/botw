#pragma once

#include "Game/Actor/AI/aiNavMoveTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NavMoveNearTarget : public NavMoveTarget {
    SEAD_RTTI_OVERRIDE(NavMoveNearTarget, NavMoveTarget)
public:
    explicit NavMoveNearTarget(const InitArg& arg);
    ~NavMoveNearTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    sead::Vector3f* getTargetPos() override;
    void copyTargetPos(sead::Vector3f* out) override;

protected:
    void calc_() override;
    virtual bool getApproachDist(f32* distance);

    // static_param at offset 0x380
    const float* mTargetVMax_s{};
    // static_param at offset 0x388
    const float* mTargetVMin_s{};
    /// Last target whose projection onto the nav mesh was in the requested height range.
    sead::Vector3f mApproachPos;
};
KSYS_CHECK_SIZE_NX150(NavMoveNearTarget, 0x3a0);

}  // namespace uking::ai
