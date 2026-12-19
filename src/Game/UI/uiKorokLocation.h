#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One entry of the list of Korok locations that the UI manager parses from the game data's
/// "KorokLocation" array. Not decompiled yet; only the fields needed by already decompiled code
/// are declared here.
class KorokLocation {
public:
    /// Name of the game data flag that records whether the Korok was found.
    const char* mFlagName = nullptr;  // 0x00
    /// Handle of the game data flag above, resolved by MapMarkerKorok::resolveFlagHandle.
    ksys::gdt::FlagHandle mFlagHandle = ksys::gdt::InvalidHandle;  // 0x08
    /// Position of the Korok on the map.
    sead::Vector3f mPos{0.0f, 0.0f, 0.0f};  // 0x0c
    sead::ListNode mListNode;               // 0x18
};
KSYS_CHECK_SIZE_NX150(KorokLocation, 0x28);

}  // namespace uking::ui
