#pragma once

#include "Game/Actor/AI/aiSwitchAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwitchHit : public SwitchAI {
    SEAD_RTTI_OVERRIDE(SwitchHit, SwitchAI)
public:
    explicit SwitchHit(const InitArg& arg);
    ~SwitchHit() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;

protected:
    bool shouldTurnOn() override;
    bool shouldTurnOff() override;
    bool isTurnOnFinished() override;
    bool isTurnOffFinished() override;

    void changeToOffWait() override;
    void changeToOnWait() override;
    void changeToOff() override;
    void changeToOn() override;

    // static_param at offset 0x38
    const float* mWaitTime_s{};
    // 0x40: time elapsed since the switch started waiting, chased towards mWaitTime_s.
    f32 mWaitTimer{};
    // 0x44: set while the actor is being hit by a sensor attack or a strong impulse.
    bool mIsHit{};
    // 0x45: set once mWaitTimer has reached mWaitTime_s.
    bool mWaitFinished{};
};
KSYS_CHECK_SIZE_NX150(SwitchHit, 0x48);

}  // namespace uking::ai
