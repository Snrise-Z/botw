#pragma once

#include <basis/seadTypes.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// The collection of child device actors that a SiteBoss creates while it is fighting.
/// Only the parts used so far are modelled; the rest of the object is left as padding until
/// the class itself is decompiled.
class SiteBossChildActors {
public:
    void sendMsg800005C(int value);

private:
    u8 _0[0x1e0];

public:
    /// 0x1e0: links to the boss's child device actors.
    ksys::act::BaseProcLink mChildDeviceLinks[20];

private:
    u8 _320[0xe30 - 0x320];
};
KSYS_CHECK_SIZE_NX150(SiteBossChildActors, 0xe30);

}  // namespace uking
