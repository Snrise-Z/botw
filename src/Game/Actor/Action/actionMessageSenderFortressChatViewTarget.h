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

namespace uking::action {

/// Sends a message that makes the linked actor look at the chat partner during a fortress chat.
class MessageSenderFortressChatViewTarget : public act::MessageSender {
public:
    explicit MessageSenderFortressChatViewTarget(ksys::MessageTransceiverBase* transceiver,
                                                 ksys::act::BaseProc* actor)
        : act::MessageSender(transceiver, cMessageType) {
        mProcLink.mLock.lock();
        mProcLink.mLink.acquire(actor, false);
        mProcLink.mLock.unlock();
    }
    ~MessageSenderFortressChatViewTarget() override;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x080000a2;
};
KSYS_CHECK_SIZE_NX150(MessageSenderFortressChatViewTarget, 0x30);

}  // namespace uking::action
