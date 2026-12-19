#pragma once

#include "Game/Actor/AI/aiMessageSender8000045.h"
#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "KingSystem/ActorSystem/actAiAi.h"

namespace uking::ai {

class RemainsFireBattleMove : public ksys::act::ai::Ai {
    SEAD_RTTI_OVERRIDE(RemainsFireBattleMove, ksys::act::ai::Ai)
public:
    explicit RemainsFireBattleMove(const InitArg& arg);
    ~RemainsFireBattleMove() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    bool reenter_(ksys::act::ai::ActionBase* other, bool x) override;
    void handlePendingChildChange_() override;
    void leave_() override;
    void loadParams_() override;
    void calc_() override;
    bool handleAck_(const ksys::MessageAck& ack) override;

protected:
    void changeToAttack();

    /// Sends message 0x08000045 to the linked actor when the battle starts or ends.
    /* 0x38 */ MessageSender8000045 mSender;
    /// Registers the actors that take part in the battle.
    /* 0x50 */ uking::act::MessageSenderBroadCast mBroadCast;
    /// Whether the broadcast registration message was acknowledged. It is reset when the AI is
    /// entered and is used to avoid re-broadcasting while an acknowledgement is pending.
    /* 0x80 */ bool mIsBroadcastAcked{};
};
KSYS_CHECK_SIZE_NX150(RemainsFireBattleMove, 0x88);

}  // namespace uking::ai
