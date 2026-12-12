#pragma once

#include "Game/Actor/AI/aiMessageReceiveCheckBasic.h"
#include "Game/Actor/AI/aiMessageReceiver8000045.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class MessageReceiveCheck : public MessageReceiveCheckBasic {
    SEAD_RTTI_OVERRIDE(MessageReceiveCheck, MessageReceiveCheckBasic)
public:
    explicit MessageReceiveCheck(const InitArg& arg);
    ~MessageReceiveCheck() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool isMessageReceived() const override;
    void resetMessageReceived() override;

protected:
    void handlePendingChildChange_() override;

    // static_param at offset 0x40
    const int* mMsgType_s{};
    /* 0x48 */ MessageReceiver8000045 mReceiver;
    /* 0x80 */ uking::act::MessageSenderBroadCast mSender;
};
KSYS_CHECK_SIZE_NX150(MessageReceiveCheck, 0xb0);

}  // namespace uking::ai
