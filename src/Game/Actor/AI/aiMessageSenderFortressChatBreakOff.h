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

/// Sends the message that breaks off a fortress chat to the linked actor.
class MessageSenderFortressChatBreakOff : public act::MessageSender {
public:
    explicit MessageSenderFortressChatBreakOff(ksys::MessageTransceiverBase* transceiver,
                                               ksys::act::BaseProc* actor)
        : act::MessageSender(transceiver, cMessageType) {
        mProcLink.mLock.lock();
        mProcLink.mLink.acquire(actor, false);
        mProcLink.mLock.unlock();
    }
    ~MessageSenderFortressChatBreakOff() override;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x080000a0;
};
KSYS_CHECK_SIZE_NX150(MessageSenderFortressChatBreakOff, 0x30);

}  // namespace uking::ai
