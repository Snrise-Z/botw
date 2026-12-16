#pragma once

#include <basis/seadTypes.h>
#include <prim/seadRuntimeTypeInfo.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class LayoutEx;
}

namespace uking::ui {

/// Describes the icon that a D-pad shortcut slot displays. Filled in by
/// ScreenMainShortCut::getSlotIconInfo.
struct SlotIconInfo {
    /// Set while the slot icons must not be updated; only the equip-off animation is refreshed.
    bool mSuppressIconUpdate = false;  // 0x00

    /// Name of the texture that shows the item in the slot.
    sead::FixedSafeString<128> mIconTextureName;  // 0x08

    /// Whether the "EquipOff" animation is shown instead of the item icon.
    bool mEquipOff = false;  // 0xa0

    /// State of the durability icon animations, or -1 if there are none.
    s32 mIconNowAnimState = -1;  // 0xa4
    /// Frame that the durability animation starts at.
    f32 mIconNowAnimFrame = 0.0f;  // 0xa8

    /// Number of arrows shown by the slot, or -1 if the slot is not a bow.
    s32 mArrowCount = -1;  // 0xac

    /// Frame of the rune icon, or -1 if the slot does not show a rune.
    f32 mSpIconFrame = -1.0f;  // 0xb0

    /// Parameter display (category, number and number animation) of the slot.
    s32 mParamValue = -1;  // 0xb4
    s32 mParamNumber = 0;  // 0xb8
    s32 mParamMode = 0;    // 0xbc

    /// Whether (and from which frame on) the "BombLoop" animation is played.
    bool mPlayBombLoop = false;  // 0xc0
    f32 mBombLoopFrame = 0.0f;   // 0xc4

    /// Frame of the category icon animation.
    u32 mCategoryIconFrame = 0;  // 0xc8

    /// Index of the effect layout to open (2 closes both effect layouts instead).
    s32 mEffectIndex = 2;  // 0xcc
    /// Layout of a neighbouring slot that the effect layout's animation is synchronised with.
    eui::LayoutEx* mEffectSyncLayout = nullptr;  // 0xd0
};
KSYS_CHECK_SIZE_NX150(SlotIconInfo, 0xd8);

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
