#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverSetParentActor : public MessageReceiverLink {
public:
    ~MessageReceiverSetParentActor() override;
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

private:
    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ SpinLock lock;
    };

    /* 0x38 */ ksys::act::BaseProcLink mParentLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverSetParentActor, 0x48);

}  // namespace uking::act
