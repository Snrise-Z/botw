#pragma once

#include "Game/Actor/AI/aiSwitchAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwitchWindHit : public SwitchAI {
    SEAD_RTTI_OVERRIDE(SwitchWindHit, SwitchAI)
public:
    explicit SwitchWindHit(const InitArg& arg);
    ~SwitchWindHit() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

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
    // 0x44: set once mWaitTimer has reached mWaitTime_s.
    bool mWaitFinished{};
    // 0x45: set while the actor is affected by wind (chemical flag bit 13).
    bool mIsWindHit{};
    // 0x46: set when the "hit ended" message is received.
    bool mReceivedHitEndMessage{};
};
KSYS_CHECK_SIZE_NX150(SwitchWindHit, 0x48);

}  // namespace uking::ai
