#pragma once

#include "Game/Actor/System/actMessageReceiverLink.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace uking::ai {

/// Receives the "repair parts" message (0x0800001f) sent to an actor that owns reusable parts.
class MessageReceiverRepairParts : public uking::act::MessageReceiverLink {
public:
    int receive(const ksys::Message& message) override;

    /* 0x38 */ ksys::act::BaseProcLink _38;
    /* 0x48 */ u32 _48 = 0;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverRepairParts, 0x50);

}  // namespace uking::ai
