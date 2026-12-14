#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
class UniteButton;
}  // namespace eui

namespace uking::ui {

/// One entry of the stamp list: a button that shows a stamp and can be selected.
class MapStampButtonEntry {
public:
    MapStampButtonEntry();
    virtual ~MapStampButtonEntry();

    /// Sets the button used by this entry and creates its pattern animator.
    void setButton(eui::UniteButton* button);

    /// Returns whether the stamp place of this entry is in the first or third group.
    bool isPlaceInGroup0Or2() const;

    /// Returns whether the stamp place of this entry is in the second group.
    bool isPlaceInGroup1() const;

    /// Returns the index of the stamp place.
    s32 getIndex() const;

    /// Sets the index of the stamp place.
    void setIndex(s32 index);

    /// The static names used by the stamp button entries.
    ///
    /// The leading region is filled by the original constructor with animation defaults (f32
    /// values and FLT_MAX sentinels); no decompiled code reads it, so it stays an opaque block.
    struct Names {
        u8 _0[0x148];                    // 0x000
        sead::SafeString mAnimName;      // 0x148
        s32 mAnimNameCount;              // 0x158
        sead::SafeString* mAnimNamePtr;  // 0x160
    };

private:
    KSYS_VISIBILITY_HIDDEN static Names sNames;

    s32 mIndex = -1;                      // 0x08
    eui::LayoutEx* mLayout = nullptr;     // 0x10
    eui::UniteButton* mButton = nullptr;  // 0x18
    eui::Animator* mAnimator = nullptr;   // 0x20
};
KSYS_CHECK_SIZE_NX150(MapStampButtonEntry, 0x28);

}  // namespace uking::ui
