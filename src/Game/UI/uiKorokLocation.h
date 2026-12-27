#pragma once

#include <basis/seadTypes.h>
#include <container/seadListImpl.h>
#include <math/seadVector.h>
#include "KingSystem/GameData/gdtFlagHandle.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ui {

/// An entry of the UI manager's "KorokLocation" list, keyed by the discovery flag.
class KorokLocation {
public:
    const char* mFlagName = nullptr;                               // 0x00
    ksys::gdt::FlagHandle mFlagHandle = ksys::gdt::InvalidHandle;  // 0x08
    sead::Vector3f mPos{0.0f, 0.0f, 0.0f};  // 0x0c
    sead::ListNode mListNode;               // 0x18
};
KSYS_CHECK_SIZE_NX150(KorokLocation, 0x28);

}  // namespace uking::ui
