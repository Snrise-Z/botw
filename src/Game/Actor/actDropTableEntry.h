#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// An entry in a drop table. The name is the internal name of the actor to create.
struct DropTableEntry {
    /* 0x00 */ s16 num;
    /* 0x02 */ u8 approach_type;
    /* 0x03 */ u8 occurrence_speed_type;
    /* 0x08 */ sead::SafeString name;
};
KSYS_CHECK_SIZE_NX150(DropTableEntry, 0x18);

}  // namespace uking::act
