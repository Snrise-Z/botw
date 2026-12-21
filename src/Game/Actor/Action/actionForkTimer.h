#pragma once

#include "Game/Actor/Action/actionForkTimerBase.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class ForkTimer : public ForkTimerBase {
    SEAD_RTTI_OVERRIDE(ForkTimer, ForkTimerBase)
public:
    explicit ForkTimer(const InitArg& arg);
    ~ForkTimer() override;

    void loadParams_() override;

protected:
    s32 getInitialTimer() override;

    // static_param at offset 0x38
    const int* mWaitFrame_s{};
    // static_param at offset 0x40
    const int* mWaitFrameRand_s{};
};
KSYS_CHECK_SIZE_NX150(ForkTimer, 0x48);

}  // namespace uking::action
