#pragma once

#include "Game/Actor/Action/actionBlownOff.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/System/Timer.h"

namespace uking::action {

class LastBossBlowOff : public BlownOff {
    SEAD_RTTI_OVERRIDE(LastBossBlowOff, BlownOff)
public:
    explicit LastBossBlowOff(const InitArg& arg);
    ~LastBossBlowOff() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

    s32 getTime() override;
    bool shouldForceFinish() override;

protected:
    void calc_() override;

    // 0x160: time left until the blow off reaction may end
    ksys::Timer mTimer;
};
KSYS_CHECK_SIZE_NX150(LastBossBlowOff, 0x170);

}  // namespace uking::action
