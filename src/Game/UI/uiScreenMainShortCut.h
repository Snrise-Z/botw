#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiSlotIconInfo.h"

namespace uking::ui {

/// The D-pad shortcut menu screen. Only the interface that ShortCutListItem needs is declared
/// here; the body of getSlotIconInfo (0x7100a20e5c) has not been decompiled yet.
class ScreenMainShortCut : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenMainShortCut, ScreenEx)

public:
    /// Fills in the icon information of the shortcut slot with the given index.
    /// @return whether the slot has an icon.
    bool getSlotIconInfo(s32 index, SlotIconInfo* info);
};

}  // namespace uking::ui
