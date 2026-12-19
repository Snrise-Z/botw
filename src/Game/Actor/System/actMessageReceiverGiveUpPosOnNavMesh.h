#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverGiveUpPosOnNavMesh : public MessageReceiverLink {
public:
    ~MessageReceiverGiveUpPosOnNavMesh() override;
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;

private:
    struct Payload {
        /* 0x00 */ u8 value;
        /* 0x04 */ SpinLock lock;
    };

    /* 0x34 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverGiveUpPosOnNavMesh, 0x40);

}  // namespace uking::act
