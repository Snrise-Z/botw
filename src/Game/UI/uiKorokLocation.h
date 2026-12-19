#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// One entry of the list of Korok locations that the UI manager parses from the game data's
/// "KorokLocation" array. Not decompiled yet; only the fields used by already decompiled code
/// are declared here.
class KorokLocation {
public:
    u8 _0[0xc];                             // 0x00
    sead::Vector3f mPos{0.0f, 0.0f, 0.0f};  // 0x0c
    sead::ListNode mListNode;               // 0x18
};
KSYS_CHECK_SIZE_NX150(KorokLocation, 0x28);

}  // namespace uking::ui
