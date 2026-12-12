#pragma once

#include "Game/Actor/Action/actionEnemyFortressChatLookBase.h"
#include "Game/Actor/Action/actionMessageSenderFortressChatTurn.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EnemyFortressChatTurn : public EnemyFortressChatLookBase {
    SEAD_RTTI_OVERRIDE(EnemyFortressChatTurn, EnemyFortressChatLookBase)
public:
    explicit EnemyFortressChatTurn(const InitArg& arg);
    ~EnemyFortressChatTurn() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    void sendChatMessage(ksys::act::BaseProcLink* link) override;
    bool isExpectedChatAck(const ksys::MessageAck& ack) const override;

    // dynamic_param at offset 0xc8
    ksys::act::BaseProcLink* mTargetActor_d{};
    // 0xd0: sender that stores the chat partner link and attaches it to outgoing messages.
    MessageSenderFortressChatTurn mSender;
};
KSYS_CHECK_SIZE_NX150(EnemyFortressChatTurn, 0x100);

}  // namespace uking::action
