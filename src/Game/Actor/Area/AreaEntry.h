#pragma once

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// An area actor that entered the player's area.
struct AreaEntry {
    /* 0x00 */ s32 mType = -1;
    /* 0x08 */ ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(AreaEntry, 0x18);

}  // namespace uking
