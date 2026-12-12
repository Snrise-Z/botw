#pragma once

#include "Game/Actor/System/actMessageSenderBroadCast.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// Holds the actors that have registered themselves with an AI, and handles the
/// messages they exchange with it.
class RegistedActorSet : public MessageSenderBroadCast {
public:
    /// A registered actor, together with an arbitrary flag chosen by the subclass.
    struct Entry {
        /* 0x00 */ ksys::act::BaseProcLink link;
        /* 0x10 */ u8 flag;
    };
    KSYS_CHECK_SIZE_NX150(Entry, 0x18);

    /* 0x30 */ Entry mLinks[0x20];

private:
    // The receivers and links that the rest of the class uses are not modelled yet.
    /* 0x330 */ u8 _330[0xb0];
};
KSYS_CHECK_SIZE_NX150(RegistedActorSet, 0x3e0);

}  // namespace uking::act
