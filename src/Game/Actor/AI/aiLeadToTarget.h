#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class LeadToTarget : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LeadToTarget, ksys::act::ai::Ai)
public:
    explicit LeadToTarget(const InitArg& arg);
    ~LeadToTarget() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void calc_() override;
    void loadParams_() override;

protected:
    void changeToLead();
    void changeToStandbyChild();

    // static_param at offset 0x38
    const float* mSuccessRadius_s{};
    // static_param at offset 0x40
    const float* mWaitDistance_s{};
    // static_param at offset 0x48
    const float* mResumeLeadDistance_s{};
    // static_param at offset 0x50
    const float* mOkPathFailRange_s{};
    // static_param at offset 0x58
    const float* mWaitFramesAfterArrive_s{};
    // static_param at offset 0x60
    const bool* mDontWaitIfLeaderIsAhead_s{};
    // dynamic_param at offset 0x68
    sead::Vector3f* mTargetPos_d{};
    // dynamic_param at offset 0x70
    ksys::act::BaseProcLink* mLeaderActor_d{};
    // 0x78
    ksys::Timer mTimer;
    // 0x84
    f32 mSuccessRadiusSq;
    // 0x88
    f32 mWaitDistanceSq;
    // 0x8c
    f32 mResumeLeadDistanceSq;
    // 0x90
    f32 mOkPathFailRangeSq;
    // 0x94
    bool mWaitFlag;
};
KSYS_CHECK_SIZE_NX150(LeadToTarget, 0x98);

}  // namespace uking::ai
