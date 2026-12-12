#pragma once

#include "Game/Actor/System/actMessageSender.h"
#include "Game/Actor/System/actSpinLock.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"

namespace uking::act {

class MessageSenderCatchWeapon : public MessageSender {
public:
    explicit MessageSenderCatchWeapon(ksys::act::Actor& actor);
    ~MessageSenderCatchWeapon() override;

    void* getUserData() override;

private:
    static constexpr u32 cMessageType = 0x0800001e;

    struct Payload {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ SpinLock lock;
    };

    /* 0x18 */ Payload mPayload;
};
KSYS_CHECK_SIZE_NX150(MessageSenderCatchWeapon, 0x30);

}  // namespace uking::act
