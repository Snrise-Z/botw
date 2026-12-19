#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverRepairWeapon : public MessageReceiverLink {
public:
    ~MessageReceiverRepairWeapon() override;
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverRepairWeapon, 0x38);

}  // namespace uking::act
