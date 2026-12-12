#pragma once

#include "Game/Actor/Action/actionEnemyFortressChatTalk.h"
#include "Game/Actor/Action/actionMessageSenderFortressChatCall.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EnemyFortressChatCall : public EnemyFortressChatTalk {
    SEAD_RTTI_OVERRIDE(EnemyFortressChatCall, EnemyFortressChatTalk)
public:
    explicit EnemyFortressChatCall(const InitArg& arg);
    ~EnemyFortressChatCall() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void sendChatMessage() override;
    bool isExpectedChatAck(const ksys::MessageAck& ack) const override;

    // 0xf0: sender that stores the chat partner link and attaches it to outgoing messages.
    MessageSenderFortressChatCall mSender;
};
KSYS_CHECK_SIZE_NX150(EnemyFortressChatCall, 0x120);

}  // namespace uking::action
