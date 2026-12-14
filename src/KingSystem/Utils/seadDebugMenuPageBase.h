#pragma once

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/Utils/Types.h"
#include "KingSystem/Utils/seadDebugMenuItemList.h"

// Declaration for a sead type that is used by the game but is missing from the pinned sead
// submodule. Keep it here until sead gains it upstream.

namespace sead {

/// A page of a debug menu.
class DebugMenuPageBase {
public:
    SEAD_RTTI_BASE(DebugMenuPageBase)

    virtual ~DebugMenuPageBase();

    /// Makes the entry at `index` the selected one.
    void setCurrentItemIndex(s32 index);

    DebugMenuItemList& getItems() { return mItems; }

protected:
    // 0x08: not decompiled yet.
    u8 _8[0xf8];

    /// The entries on this page, in the order they are displayed.
    DebugMenuItemList mItems;  // 0x100
};
KSYS_CHECK_SIZE_NX150(DebugMenuPageBase, 0x118);

}  // namespace sead
