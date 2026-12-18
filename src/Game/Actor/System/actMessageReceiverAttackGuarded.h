#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverAttackGuarded : public MessageReceiverLink {
public:
    ~MessageReceiverAttackGuarded() override;
    bool receive(const ksys::Message& message) override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverAttackGuarded, 0x38);

}  // namespace uking::act
