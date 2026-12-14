#pragma once

#include <math/seadVector.h>
#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SetTargetPosForAngryKokko : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SetTargetPosForAngryKokko, ksys::act::ai::Ai)
public:
    explicit SetTargetPosForAngryKokko(const InitArg& arg);
    ~SetTargetPosForAngryKokko() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;
    /// Computes the next target position. Returns false once the maximum number of updates
    /// has been reached.
    bool calcNextTargetPos(sead::Vector3f* out);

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
    // dynamic_param at offset 0x68
    ksys::act::BaseProcLink* mTargetActor_d{};

    // 0x70
    ksys::Timer mTimer;
    // 0x7c
    s32 mNumUpdates{};
};
KSYS_CHECK_SIZE_NX150(SetTargetPosForAngryKokko, 0x80);

}  // namespace uking::ai
