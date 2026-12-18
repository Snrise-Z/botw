#pragma once

#include "Game/Actor/System/actLockedProcLink.h"
#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "repair parts" message (0x0800001f) sent to an actor that owns reusable parts.
class MessageReceiverRepairParts : public uking::act::MessageReceiverLink {
public:
    bool receive(const ksys::Message& message) override;

    /// Link to the actor that requested the repair, together with the lock that protects it.
    /* 0x38 */ uking::act::LockedProcLink mTargetLink;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverRepairParts, 0x50);

}  // namespace uking::ai
