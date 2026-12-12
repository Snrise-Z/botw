#pragma once

#include "Game/Actor/Action/actionMessageReceiverFortressChatBreakOff.h"
#include "Game/Actor/Action/actionMessageReceiverFortressChatReply.h"
#include "KingSystem/ActorSystem/actAiAction.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace ksys {
class Message;
class MessageAck;
}  // namespace ksys

namespace uking::action {

class EnemyFortressChatTalk : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EnemyFortressChatTalk, ksys::act::ai::Action)
public:
    explicit EnemyFortressChatTalk(const InitArg& arg);
    ~EnemyFortressChatTalk() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
    bool handleMessage_(const ksys::Message& message) override;
    bool handleAck_(const ksys::MessageAck& ack) override;

    /// Sends a chat message to a chat partner and waits for its acknowledgement.
    virtual void sendChatMessage();
    /// Returns whether the acknowledgement was sent by the chat partner this action talks to.
    virtual bool isExpectedChatAck(const ksys::MessageAck& ack) const;

    /// Picks a random actor that has registered itself with this actor's AI.
    ksys::act::BaseProcLink* pickRandomChatPartner();
    /// Like pickRandomChatPartner, but only considers actors that have the enemy flag set.
    ksys::act::BaseProcLink* pickRandomChatPartnerWithEnemyFlag();

    // static_param at offset 0x20
    const int* mTryNum_s{};
    // static_param at offset 0x28
    const int* mTimeOut_s{};
    // dynamic_param at offset 0x30
    ksys::act::BaseProcLink* mTargetActor_d{};
    // aitree_variable at offset 0x38
    void* mRegistedActorUnit_a{};

    /* 0x40 */ MessageReceiverFortressChatReply mReply;
    /* 0x90 */ MessageReceiverFortressChatBreakOff mBreakOff;
    /* 0xe0 */ s32 mRemainingTries{};
    /* 0xe4 */ f32 mTimeoutTimer{};
    /* 0xe8 */ bool mIsSuccess{};
    /* 0xe9 */ bool mIsReady{};
};
KSYS_CHECK_SIZE_NX150(EnemyFortressChatTalk, 0xf0);

}  // namespace uking::action
