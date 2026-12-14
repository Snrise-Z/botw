#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// Shows how many stamp places the player can still use.
class MapStampMaxNum {
public:
    MapStampMaxNum();
    virtual ~MapStampMaxNum();

    /// Sets the layout used by the widget and looks up its animation and label.
    void setup(eui::LayoutEx* layout);

    /// Updates the number shown by the widget.
    void update();

    /// The static names used by the stamp maximum number widget.
    ///
    /// The leading region is filled by the original constructor with animation defaults (f32
    /// values and FLT_MAX sentinels); no decompiled code reads it, so it stays an opaque block.
    struct Names {
        u8 _0[0x148];                    // 0x000
        sead::SafeString mAnimName;      // 0x148
        s32 mAnimNameCount;              // 0x158
        sead::SafeString* mAnimNamePtr;  // 0x160
        u32 mWidgetIndex;                // 0x168
        sead::SafeString* mWidgetNames;  // 0x170
        sead::SafeString mWidgetName0;   // 0x178
        sead::SafeString mWidgetName1;   // 0x188
    };

private:
    KSYS_VISIBILITY_HIDDEN static Names sNames;

    eui::LayoutEx* mLayout = nullptr;    // 0x08
    eui::Animator* mAnimator = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(MapStampMaxNum, 0x18);

}  // namespace uking::ui
