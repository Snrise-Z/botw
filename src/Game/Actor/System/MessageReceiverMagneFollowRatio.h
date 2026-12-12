#pragma once

#include <basis/seadTypes.h>

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking {

/// Receiver for the message that carries the magnet follow ratio. The ratio is stored in the
/// payload slot of the base class.
class MessageReceiverMagneFollowRatio : public act::MessageReceiverLink {
public:
    MessageReceiverMagneFollowRatio();
    ~MessageReceiverMagneFollowRatio() override;
    int receive(const ksys::Message& message) override;
};

}  // namespace uking
