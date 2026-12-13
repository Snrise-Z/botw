#pragma once

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A registered actor, together with whether it has acknowledged the registration message.
struct RegistedActorEntry {
    /* 0x00 */ ksys::act::BaseProcLink link;
    /* 0x10 */ bool acked;
};
KSYS_CHECK_SIZE_NX150(RegistedActorEntry, 0x18);

}  // namespace uking::act
