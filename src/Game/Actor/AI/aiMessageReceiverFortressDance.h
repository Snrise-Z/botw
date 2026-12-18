#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the message that asks this actor to dance during a fortress chat.
class MessageReceiverFortressDance : public uking::act::MessageReceiverLink {
public:
    ~MessageReceiverFortressDance() override;

    bool receive(const ksys::Message& message) override;

    /// The actor that asked this actor to dance.
    /* 0x38 */ ksys::act::BaseProcLink mTargetLink;
    /// The value from the sender's payload. Initialised to -1 by the constructor of the object
    /// that contains this receiver (uking::ai::EnemyFortressChatHelper).
    /* 0x48 */ u32 mValue = -1;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverFortressDance, 0x50);

}  // namespace uking::ai
