#pragma once

#include "KingSystem/ActorSystem/actAiBehavior.h"
#include "KingSystem/Utils/Types.h"

namespace uking::behavior {

class GanonBeastFirstMessage : public ksys::act::ai::Behavior {
    SEAD_RTTI_OVERRIDE(GanonBeastFirstMessage, ksys::act::ai::Behavior)
public:
    explicit GanonBeastFirstMessage(const InitArg& arg);
    ~GanonBeastFirstMessage() override;

    bool init_(sead::Heap* heap) override;
    void calc() override;
    void enter() override;
    void leave() override;
    void loadParams() override;

private:
    enum class State : s32 {
        Ready,
        Delay,
        WaitingForClose,
        Interval,
        Finished,
        Disabled,
    };

    const s32* mCloseOption_s{};
    const s32* mDelayTimer_s{};
    const s32* mType_s{};
    const s32* mInterval_s{};
    const bool* mOnce_s{};
    sead::SafeString mMstxtName;
    sead::SafeString mLabelName;
    sead::SafeString mLabelName2;
    sead::SafeString mLabelName3;
    s32* mGanonBeastVoiceSequenceCount_a{};
    void* mSimpleDialogUnit_a{};
    void** mAcquiredDialogSlot = nullptr;
    f32 mTimer = 0.0f;
    s32 mNextMessageIndex = 0;
    State mState = State::Ready;
    bool mSequenceCounted = false;
};
KSYS_CHECK_SIZE_NX150(GanonBeastFirstMessage, 0xb8);

}  // namespace uking::behavior
