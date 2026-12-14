#pragma once

#include <math/seadVector.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SetTargetPosToPlayer : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SetTargetPosToPlayer, ksys::act::ai::Ai)
public:
    explicit SetTargetPosToPlayer(const InitArg& arg);
    ~SetTargetPosToPlayer() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    /// Computes a random position near the player. Returns false once the maximum number of
    /// updates has been reached.
    bool calcNextTargetPosNearPlayer(sead::Vector3f* out);

    // static_param at offset 0x38
    const int* mUpdateTargetInterval_s{};
    // static_param at offset 0x40
    const int* mMaxUpdateNum_s{};
    // static_param at offset 0x48
    const float* mAddLength_s{};
    // static_param at offset 0x50
    const float* mHeightOffset_s{};
    // static_param at offset 0x58
    const float* mRandRange_s{};
    // static_param at offset 0x60
    const float* mRandRate_s{};

    // 0x68
    ksys::Timer mTimer;
    // 0x74
    s32 mUpdateCount{};
};
KSYS_CHECK_SIZE_NX150(SetTargetPosToPlayer, 0x78);

}  // namespace uking::ai
