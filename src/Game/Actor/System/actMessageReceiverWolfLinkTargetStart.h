#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class MessageReceiverWolfLinkTargetStart : public MessageReceiverLink {
public:
    ~MessageReceiverWolfLinkTargetStart() override;
    bool receive(const ksys::Message& message) override;
    void resetPayload() override;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverWolfLinkTargetStart, 0x38);

}  // namespace uking::act
