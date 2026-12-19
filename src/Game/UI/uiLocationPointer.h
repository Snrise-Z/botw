#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One entry of the list of location pointers that the UI manager parses from the game data's
/// "LocationPointer" arrays. Not decompiled yet; only the fields used by already decompiled code
/// are declared here.
class LocationPointer {
public:
    u8 _0[0x18];                                    // 0x00
    sead::Vector3f mTranslation{0.0f, 0.0f, 0.0f};  // 0x18
    u8 _24[0x40 - 0x24];                            // 0x24
    sead::ListNode mListNode;                       // 0x40
};
KSYS_CHECK_SIZE_NX150(LocationPointer, 0x50);

}  // namespace uking::ui
