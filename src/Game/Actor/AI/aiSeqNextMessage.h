#pragma once

#include "Game/Actor/AI/aiMessageReceiverSeqNext.h"
#include "Game/Actor/AI/aiSeqTwoAction.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class SeqNextMessage : public SeqTwoAction {
    SEAD_RTTI_OVERRIDE(SeqNextMessage, SeqTwoAction)
public:
    explicit SeqNextMessage(const InitArg& arg);
    ~SeqNextMessage() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    bool handleMessage_(const ksys::Message& message) override;

protected:
    void calc_() override;
    bool shouldChangeToSecondAction() const override;

    // static_param at offset 0x50
    const int* mDelayTimeMax_s{};
    /// The "next" message receiver; its payload is the sender of the message.
    /* 0x58 */ MessageReceiverSeqNext mReceiver;
    /// Counts down from a random delay once the message has been received.
    /* 0x90 */ f32 mTimer{};
    // 0x94
    s32 mDelayTimeMin{};
    // 0x98
    s32 mDelayTimeMax{};
    /// Set once the message has been received and the timer is running.
    // 0x9c
    bool mIsWaiting{};
};
KSYS_CHECK_SIZE_NX150(SeqNextMessage, 0xa0);

}  // namespace uking::ai
