#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class NavMeshTurnAwayFromHitPos : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NavMeshTurnAwayFromHitPos, ksys::act::ai::Ai)
public:
    explicit NavMeshTurnAwayFromHitPos(const InitArg& arg);
    ~NavMeshTurnAwayFromHitPos() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sweeps turn directions around the actor and stores the first one from which the nav mesh has
    /// a clear line of sight in mClearTurnDir.
    void findClearTurnDir();

    // static_param at offset 0x38
    const int* mNumLOSCheckMax_s{};
    // static_param at offset 0x40
    const float* mLOSCheckLength_s{};
    // static_param at offset 0x48
    const bool* mMoveToSafePosAfterTurn_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mHitPos_d{};
    // dynamic_param at offset 0x58
    sead::Vector3f* mTargetPos_d{};
    // 0x60
    sead::Vector3f mClearTurnDir{0.0f, 0.0f, 0.0f};
};
KSYS_CHECK_SIZE_NX150(NavMeshTurnAwayFromHitPos, 0x70);

}  // namespace uking::ai
