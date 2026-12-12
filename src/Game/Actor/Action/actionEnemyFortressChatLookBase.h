#pragma once

#include <container/seadSafeArray.h>
#include <prim/seadBitFlag.h>
#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys {
class Message;
class MessageAck;
namespace act {
class BaseProcLink;
}
}  // namespace ksys

namespace uking::action {

class EnemyFortressChatLookBase : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EnemyFortressChatLookBase, ksys::act::ai::Action)
public:
    explicit EnemyFortressChatLookBase(const InitArg& arg);
    ~EnemyFortressChatLookBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    /// Sends a chat message to the given chat partner.
    virtual void sendChatMessage(ksys::act::BaseProcLink* link) {}
    /// Returns whether the acknowledgement was sent by the chat partner this action talks to.
    virtual bool isExpectedChatAck(const ksys::MessageAck& ack) const { return false; }

    // static_param at offset 0x20
    const int* mTryNum_s{};
    // dynamic_param at offset 0x28
    ksys::act::BaseProcLink* mTargetActor_d{};
    // aitree_variable at offset 0x30
    void* mRegistedActorUnit_a{};
    // 0x38
    sead::BitFlag32 mSentFlags{};
    // 0x3c
    sead::BitFlag32 mWaitingFlags{};
    // 0x40
    sead::BitFlag32 mIgnoredFlags{};
    // 0x44: number of chat attempts left per registered actor slot.
    sead::SafeArray<u32, 0x20> mRemainingTries;
};
KSYS_CHECK_SIZE_NX150(EnemyFortressChatLookBase, 0xc8);

}  // namespace uking::action
