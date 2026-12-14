#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/actMessageSender.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageTransceiverBase;
namespace act {
class BaseProc;
}  // namespace act
}  // namespace ksys

namespace uking::ai {

/// Sends the message that replies to a fortress chat call to the linked actor.
class MessageSenderFortressChatReply : public act::MessageSender {
public:
    explicit MessageSenderFortressChatReply(ksys::MessageTransceiverBase* transceiver,
                                            ksys::act::BaseProc* actor)
        : act::MessageSender(transceiver, cMessageType) {
        mProcLink.mLock.lock();
        mProcLink.mLink.acquire(actor, false);
        mProcLink.mLock.unlock();
    }
    ~MessageSenderFortressChatReply() override;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x0800009f;
};
KSYS_CHECK_SIZE_NX150(MessageSenderFortressChatReply, 0x30);

}  // namespace uking::ai
