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

/// Sends a message that makes the linked actor speak during a fortress chat.
class MessageSenderFortressChatSpeak : public act::MessageSender {
public:
    explicit MessageSenderFortressChatSpeak(ksys::MessageTransceiverBase* transceiver,
                                            ksys::act::BaseProc* actor)
        : act::MessageSender(transceiver, cMessageType) {
        mProcLink.mLock.lock();
        mProcLink.mLink.acquire(actor, false);
        mProcLink.mLock.unlock();
    }
    ~MessageSenderFortressChatSpeak() override;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x0800009e;
};
KSYS_CHECK_SIZE_NX150(MessageSenderFortressChatSpeak, 0x30);

}  // namespace uking::action
