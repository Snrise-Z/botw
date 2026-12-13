#pragma once

#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace uking::event {

/// The default equipment names that EventMgr compares event parameters against. In the original
/// binary these are members of a large static configuration object; only the names are modelled.
struct EventMgrDefaultEquipment {
    u8 _00[0x148];           // 0x000
    sead::SafeString bow;    // 0x148
    sead::SafeString left;   // 0x158
    sead::SafeString right;  // 0x168
};

}  // namespace uking::event
