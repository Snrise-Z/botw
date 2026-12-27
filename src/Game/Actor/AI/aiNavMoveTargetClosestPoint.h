#pragma once

#include "Game/Actor/AI/aiNavMoveNearTarget.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NavMoveTargetClosestPoint : public NavMoveNearTarget {
    SEAD_RTTI_OVERRIDE(NavMoveTargetClosestPoint, NavMoveNearTarget)
public:
    explicit NavMoveTargetClosestPoint(const InitArg& arg);
    ~NavMoveTargetClosestPoint() override;

    void loadParams_() override;

protected:
    bool getApproachDist(f32* distance) override;

    // static_param at offset 0x3a0
    const float* mSearchRadius_s{};
};
KSYS_CHECK_SIZE_NX150(NavMoveTargetClosestPoint, 0x3a8);

}  // namespace uking::ai
