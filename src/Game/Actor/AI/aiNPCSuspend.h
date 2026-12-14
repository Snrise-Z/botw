#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actAiAi.h"
#include "KingSystem/System/Timer.h"

namespace uking::ai {

class NPCSuspend : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(NPCSuspend, ksys::act::ai::Ai)
public:
    explicit NPCSuspend(const InitArg& arg);
    ~NPCSuspend() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // static_param at offset 0x38
    const int* mWaitTime_s{};
    // static_param at offset 0x40
    const int* mEndMoveTime_s{};
    // static_param at offset 0x48
    const int* mRetryCount_s{};
    // static_param at offset 0x50
    const float* mSearchRadius_s{};
    // dynamic_param at offset 0x58
    sead::SafeString mASName_d{};
    // 0x68
    s32 mRetryCount = 1;
    // 0x6c
    ksys::Timer mWaitTimer;
    // 0x78
    ksys::Timer mMoveTimer;
};
KSYS_CHECK_SIZE_NX150(NPCSuspend, 0x88);

}  // namespace uking::ai
