#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One entry of the list of location pointers that the UI manager parses from the game data's
/// "LocationPointer" arrays. Not decompiled yet; only the fields needed by already decompiled
/// code are declared here.
class LocationPointer {
    // The original entry is polymorphic; the vtable pointer sits at 0x00.
    virtual ~LocationPointer();

public:
    /// Which map levels show the location (a bit mask, one bit per level).
    s32 mShowLevel = -1;  // 0x08
    /// The type of the pointer.
    s32 mPointerType = -1;  // 0x0c
    /// Message id of the location's name.
    const char* mMessageId = nullptr;  // 0x10
    /// Position of the location on the map.
    sead::Vector3f mTranslation{0.0f, 0.0f, 0.0f};  // 0x18
    /// Name of the game data flag that controls the location's visibility.
    const char* mSaveFlagName = nullptr;  // 0x28
    /// Handle of the game data flag above, resolved by resolveFlagHandle.
    ksys::gdt::FlagHandle mSaveFlag = ksys::gdt::InvalidHandle;  // 0x30
    /// Value of the game data flag above.
    s32 mSaveFlagValue = 0;  // 0x34
    /// Whether the flag value has been read.
    bool mSaveFlagValueRead = false;  // 0x38
    s32 _3c = -1;                     // 0x3c
    sead::ListNode mListNode;         // 0x40
};
KSYS_CHECK_SIZE_NX150(LocationPointer, 0x50);

}  // namespace uking::ui
