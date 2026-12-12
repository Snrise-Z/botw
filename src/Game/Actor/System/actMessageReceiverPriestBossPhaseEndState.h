#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverPriestBossPhaseEndState : public MessageReceiverLink {
public:
    ~MessageReceiverPriestBossPhaseEndState() override;
    int receive(const ksys::Message& message) override;

private:
    struct Payload {
        /* 0x00 */ u32 _0;
        /* 0x04 */ u32 _4;
        /* 0x08 */ ksys::act::BaseProcLink link;
        /* 0x18 */ SpinLock lock;
    };

    /* 0x34 */ u32 _34;
    /* 0x38 */ u32 _38;
    /* 0x3c */ u32 _3c;
    /* 0x40 */ ksys::act::BaseProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverPriestBossPhaseEndState, 0x50);

}  // namespace uking::act
