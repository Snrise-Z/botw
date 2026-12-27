#pragma once

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

class LynelNoticeAttacked : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(LynelNoticeAttacked, ksys::act::ai::Ai)
public:
    explicit LynelNoticeAttacked(const InitArg& arg);
    ~LynelNoticeAttacked() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    bool isFailed() const override;
    bool isFinished() const override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mRepeatMax_s{};
    // static_param at offset 0x40
    const int* mRepeatResetTime_s{};
    // static_param at offset 0x48
    const float* mForceReturnDistFromHomePos_s{};
    // dynamic_param at offset 0x50
    sead::Vector3f* mTargetPos_d{};
    // aitree_variable at offset 0x58
    int* mLynelNoticeAttackRepeatNum_a{};

private:
    bool shouldReturnHome() const;
    void changeToFindChild();

    /* 0x60 */ sead::Vector3f mStartPos{0.0f, 0.0f, 0.0f};
    /* 0x6c */ ksys::Timer mRepeatResetTimer;
};
KSYS_CHECK_SIZE_NX150(LynelNoticeAttacked, 0x78);

}  // namespace uking::ai
