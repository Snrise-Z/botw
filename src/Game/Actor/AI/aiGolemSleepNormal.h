#pragma once

#include "Game/Actor/AI/aiMessageSenderWeakPointLockOnDisable.h"
#include "Game/Actor/AI/aiMessageSenderWeakPointLockOnEnable.h"
#include "Game/Actor/AI/aiSleepNormal.h"
#include "Game/Actor/Damage/actNoReactionDamageCallback.h"

namespace uking::ai {

class GolemSleepNormal : public SleepNormal {
    SEAD_RTTI_OVERRIDE(GolemSleepNormal, SleepNormal)
public:
    explicit GolemSleepNormal(const InitArg& arg);
    ~GolemSleepNormal() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleAck_(const ksys::MessageAck& ack) override;

protected:
    void calc_() override;
    void changeToWakeUp() override;

    /* 0x60 */ void* mGolemChemicalController_a{};
    /* 0x68 */ act::NoReactionDamageCallback mDamageCallback;
    /* 0x90 */ MessageSenderWeakPointLockOnEnable mEnableLockOn;
    /* 0xa8 */ MessageSenderWeakPointLockOnDisable mDisableLockOn;
};
KSYS_CHECK_SIZE_NX150(GolemSleepNormal, 0xc0);

}  // namespace uking::ai
