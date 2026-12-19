#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// Placement data attached to a map marker. The UI manager keeps these entries in a list and the
/// map markers point back to them.
struct MapMarkerData {
    u64 _0;                             // 0x00
    const char* mMessageKey;            // 0x08
    const char* mFlagName;              // 0x10
    ksys::gdt::FlagHandle mFlagHandle;  // 0x18
    s32 mVisibility;                    // 0x1c
    u8 _20[0x8];                        // 0x20
    const char* mWarpStageName;         // 0x28
    const char* mWarpStartPosName;      // 0x30
    sead::Vector3f mPos;                // 0x38
    u8 _44[0x4];                        // 0x44
    s32 mKind;                          // 0x48
    u8 _4c[0xc];                        // 0x4c
    sead::ListNode mListNode;           // 0x58
};
KSYS_CHECK_SIZE_NX150(MapMarkerData, 0x68);

}  // namespace uking::ui
