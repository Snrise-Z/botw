#pragma once

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

class GiantEnemy;

/// The links from a giant to the four giant armour pieces it is wearing. The giant back-pointer
/// is stored first so that the armour functions can reach the giant from the link set.
struct GiantArmorLinks {
    explicit GiantArmorLinks(GiantEnemy* giant) : mGiant(giant) {}

    GiantEnemy* mGiant;                 // 0x00
    ksys::act::BaseProcLink mLinks[4];  // 0x08
};
KSYS_CHECK_SIZE_NX150(GiantArmorLinks, 0x48);

}  // namespace uking::act
