#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class InsectRoam : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(InsectRoam, ksys::act::ai::Ai)
public:
    explicit InsectRoam(const InitArg& arg);
    ~InsectRoam() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Computes a new random destination and switches to the "wander walk" child.
    void changeToWanderWalkChild();

    // static_param at offset 0x38
    const float* mTerritoryRadius_s{};
    // static_param at offset 0x40
    const float* mTerritoryRadiusRnd_s{};
    // static_param at offset 0x48
    const float* mMoveDist_s{};
    // static_param at offset 0x50
    const float* mMoveSpeed_s{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // 0x60
    bool mIsFailed{};
    // 0x64
    f32 mTerritoryRadius{};
    // 0x68
    sead::Vector3f mDirection;
    // 0x74
    sead::Vector3f mTargetPos;
    // 0x80
    sead::Vector3f mHomeDirection;
    // 0x8c
    sead::Vector3f mHomePos;
    // 0x98
    sead::Vector3f mForwardDirection{0.0f, 0.0f, 0.0f};
    // 0xa4
    ksys::Timer mTimer{};
};
KSYS_CHECK_SIZE_NX150(InsectRoam, 0xb0);

/// Picks a random wander destination around the actor and updates @a direction accordingly.
void calcRandomWanderDest(InsectRoam* ai, sead::Vector3f* target_pos, sead::Vector3f* direction);

}  // namespace uking::ai
