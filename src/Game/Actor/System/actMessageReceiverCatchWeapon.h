#pragma once

#include <prim/seadStorageFor.h>
#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverCatchWeapon : public MessageReceiverLink {
public:
    MessageReceiverCatchWeapon();
    ~MessageReceiverCatchWeapon() override;
    bool receive(const ksys::Message& message) override;

private:
    // Held in raw storage because the constructor initialises the link with
    // constructLockedProcLink() instead of letting the member be constructed implicitly.
    /* 0x38 */ sead::StorageFor<LockedProcLink> mLockedProcLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverCatchWeapon, 0x50);

}  // namespace uking::act
