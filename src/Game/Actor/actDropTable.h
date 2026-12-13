#pragma once

#include <basis/seadTypes.h>
#include "Game/Actor/actDropTableEntry.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

/// A list of drop table entries.
struct DropTable {
    /* 0x00 */ s32 count;
    /* 0x08 */ DropTableEntry* entries;
};
KSYS_CHECK_SIZE_NX150(DropTable, 0x10);

}  // namespace uking::act
