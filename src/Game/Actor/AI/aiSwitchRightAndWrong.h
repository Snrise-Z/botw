#pragma once

#include "Game/Actor/AI/aiSwitchAI.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SwitchRightAndWrong : public SwitchAI {
    SEAD_RTTI_OVERRIDE(SwitchRightAndWrong, SwitchAI)
public:
    explicit SwitchRightAndWrong(const InitArg& arg);
    ~SwitchRightAndWrong() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void calc_() override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    bool isSignalOn() override;
    bool shouldTurnOn() override;
    bool shouldTurnOff() override;
    bool isTurnOnFinished() override;
    bool isTurnOffFinished() override;
    void onNoStateChange() override;

    void changeToOffWait() override;
    void changeToOnWait() override;
    void changeToOff() override;
    void changeToOn() override;

    /// Whether the switch should transition to the initial "on" child (初回オン).
    virtual bool shouldTurnOnFirstTimeMaybe();
    /// Transitions to the initial "on" child (初回オン).
    virtual void changeToFirstOn();

    // static_param at offset 0x38
    const float* mWaitTime_s{};
    // 0x40: time elapsed since the switch started waiting, chased towards mWaitTime_s.
    f32 mTimer{};
    // 0x44: set once mTimer has reached mWaitTime_s.
    bool mWaitFinished{};
    // 0x45: set when the "correct" message (0x0800007f) is received.
    bool mReceivedOnMessage{};
    // 0x46: set when the "miss" message (0x08000080) is received.
    bool mReceivedOffMessage{};
    // 0x47: set while the next transition to オン should use 初回オン.
    bool mIsFirstOn{true};
};
KSYS_CHECK_SIZE_NX150(SwitchRightAndWrong, 0x48);

}  // namespace uking::ai
