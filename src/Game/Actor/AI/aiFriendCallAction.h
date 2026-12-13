#pragma once

#include "Game/Actor/AI/aiMessageReceiverCallCancelMaybe.h"
#include "Game/Actor/Action/actionMessageSenderTargetNotice.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class FriendCallAction : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(FriendCallAction, ksys::act::ai::Ai)
public:
    explicit FriendCallAction(const InitArg& arg);
    ~FriendCallAction() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    void sendCallMessageAndChangeToCallChild();
    void changeToWaitChild();
    void changeToActionChild();
    bool isTargetNear() const;

    // static_param at offset 0x38
    const int* mWeaponIdx_s{};
    // static_param at offset 0x40
    const float* mNearDistH_s{};
    // static_param at offset 0x48
    const float* mNearDistVMax_s{};
    // static_param at offset 0x50
    const float* mNearDistVMin_s{};
    // dynamic_param at offset 0x58
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0x60
    uking::action::MessageSenderTargetNotice mSender;
    // 0x90
    MessageReceiverCallCancelMaybe mReceiver;
    // 0xd8 (unused: only zero-initialized)
    u32 _d8 = 0;
    // 0xdc (unused: layout only; no decompiled code accesses it)
    u32 _dc;
    // 0xe0 (unused: only zero-initialized)
    bool _e0 = false;
};
KSYS_CHECK_SIZE_NX150(FriendCallAction, 0xe8);

}  // namespace uking::ai
