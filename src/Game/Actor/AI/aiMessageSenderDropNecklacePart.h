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

/// Tells the linked actor to drop the necklace part it is holding.
class MessageSenderDropNecklacePart : public act::MessageSender {
public:
    explicit MessageSenderDropNecklacePart(ksys::MessageTransceiverBase* transceiver,
                                           ksys::act::BaseProc* actor)
        : act::MessageSender(transceiver, cMessageType) {
        mProcLink.mLock.lock();
        mProcLink.mLink.acquire(actor, false);
        mProcLink.mLock.unlock();
    }

    ~MessageSenderDropNecklacePart() override;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x080000ab;
};
KSYS_CHECK_SIZE_NX150(MessageSenderDropNecklacePart, 0x30);

}  // namespace uking::ai
