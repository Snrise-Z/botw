#pragma once

#include "Game/Actor/Action/actionEnemyFortressChatTalk.h"
#include "Game/Actor/Action/actionMessageReceiverFortressChatViewTargetRequest.h"
#include "Game/Actor/Action/actionMessageSenderFortressChatSpeak.h"
#include "Game/Actor/Action/actionMessageSenderFortressChatViewTarget.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EnemyFortressChatSpeak : public EnemyFortressChatTalk {
    SEAD_RTTI_OVERRIDE(EnemyFortressChatSpeak, EnemyFortressChatTalk)
public:
    explicit EnemyFortressChatSpeak(const InitArg& arg);
    ~EnemyFortressChatSpeak() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void sendChatMessage() override;
    bool isExpectedChatAck(const ksys::MessageAck& ack) const override;
    bool handleMessage_(const ksys::Message& message) override;

    // 0xf0: sender that stores the chat partner link and attaches it to the speak message.
    MessageSenderFortressChatSpeak mSpeakSender;
    // 0x120: receiver for requests from another actor to look at a chat target.
    MessageReceiverFortressChatViewTargetRequest mViewTargetRequest;
    // 0x170: sender that attaches the picked chat partner to the view target message.
    MessageSenderFortressChatViewTarget mViewTargetSender;
};
KSYS_CHECK_SIZE_NX150(EnemyFortressChatSpeak, 0x1a0);

}  // namespace uking::action
