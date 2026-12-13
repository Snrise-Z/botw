#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "target notice" message sent by a MessageSenderTargetNotice.
class MessageReceiverTargetNotice : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverTargetNotice() override;

    int receive(const ksys::Message& message) override;

    /// Link to the actor the sender noticed.
    ksys::act::BaseProcLink& getTargetLink() { return mTargetLink; }
    const ksys::act::BaseProcLink& getTargetLink() const { return mTargetLink; }

private:
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverTargetNotice, 0x48);

}  // namespace uking::ai
