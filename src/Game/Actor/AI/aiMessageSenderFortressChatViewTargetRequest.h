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

/// Asks the linked actor to look at the actor that should be viewed during a fortress chat.
class MessageSenderFortressChatViewTargetRequest : public act::MessageSender {
public:
    explicit MessageSenderFortressChatViewTargetRequest(ksys::MessageTransceiverBase* transceiver,
                                                        ksys::act::BaseProc* actor)
        : act::MessageSender(transceiver, cMessageType) {
        mProcLink.mLock.lock();
        mProcLink.mLink.acquire(actor, false);
        mProcLink.mLock.unlock();
    }
    ~MessageSenderFortressChatViewTargetRequest() override;

    void* getUserData() override { return &mProcLink; }

    // 0x18
    act::LockedProcLink mProcLink;

private:
    static constexpr u32 cMessageType = 0x080000a3;
};
KSYS_CHECK_SIZE_NX150(MessageSenderFortressChatViewTargetRequest, 0x30);

}  // namespace uking::ai
