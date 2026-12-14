#pragma once

#include <prim/seadSafeString.h>

#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace uking {

/// A named location that an AreaLocation actor registered with the manager.
struct AreaLocationInfo {
    /* 0x000 */ sead::FixedSafeString<256> mName{""};
    /* 0x118 */ s32 mPriority = -1;
    /* 0x11c */ s32 mType = -1;
    /* 0x120 */ ksys::act::BaseProcLink mLink;
};
KSYS_CHECK_SIZE_NX150(AreaLocationInfo, 0x130);

/// Copies the name, priority, type and proc link of a location to another.
void copyAreaLocationMessageInfoMaybe(AreaLocationInfo& dest, const AreaLocationInfo& src);

}  // namespace uking
