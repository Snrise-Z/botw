#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class SwarmEscapeDie : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(SwarmEscapeDie, ksys::act::ai::Ai)
public:
    explicit SwarmEscapeDie(const InitArg& arg);
    ~SwarmEscapeDie() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

private:
    void changeToAscend();
    void changeToGatherChild();
    void changeToFleeChild();
    inline void updateFleeTarget();

protected:
    /* 0x38 */ const int* mTime_s{};
    /* 0x40 */ const float* mRiseHeight_s{};
    /* 0x48 */ const float* mRiseDist_s{};
    /* 0x50 */ const float* mEndDist_s{};

    /// The original leaves the timer's rate at zero, even on entry.
    /* 0x58 */ ksys::Timer mEscapeTimer{};
    /// Passed to the gather, ascend and flee children as TargetPos.
    /* 0x64 */ sead::Vector3f mTargetPos;
};
KSYS_CHECK_SIZE_NX150(SwarmEscapeDie, 0x70);

}  // namespace uking::ai
