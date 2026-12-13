#pragma once

#include "Game/Actor/Action/actionSendMessage.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::action {

class SendMessageBroadCast : public SendMessage {
    SEAD_RTTI_OVERRIDE(SendMessageBroadCast, SendMessage)
public:
    explicit SendMessageBroadCast(const InitArg& arg);
    ~SendMessageBroadCast() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void doSendMessage() override;

    // static_param at offset 0x28
    const int* mMsgType_s{};
    // 0x30: tracks the actor that received the broadcast message.
    ksys::act::BaseProcLink mRegistLink;
    // 0x40
    uking::act::MessageSenderBroadCast mSender;
};
KSYS_CHECK_SIZE_NX150(SendMessageBroadCast, 0x70);

}  // namespace uking::action
