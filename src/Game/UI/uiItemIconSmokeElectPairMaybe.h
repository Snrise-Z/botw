#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class LayoutEx;
}

namespace nn::ui2d {
class Pane;
}

namespace uking::ui {

/// Holds the pair of effect layouts ("Pa_IconSmoke_00" and "Pa_IconElect_00") that item icon
/// parts reparent onto their slot pane.
class ItemIconSmokeElectPairMaybe {
public:
    ItemIconSmokeElectPairMaybe();
    virtual ~ItemIconSmokeElectPairMaybe();

    /// Sets the smoke layout and the electric layout.
    /// The body (0x7100932f74) has not been decompiled yet; only its signature is known.
    void init(eui::LayoutEx* smoke_layout, eui::LayoutEx* elect_layout);

    /// @return the smoke layout for index 0, the electric layout for index 1, or null.
    eui::LayoutEx* getLayout(s32 index);

    /// Closes the layout with the given index. When @a onlyIfOpening is set the layout is only
    /// closed while it is still opening, using a normal close animation; otherwise it is forced
    /// closed whenever it is not already closed.
    void closeByIndex(s32 index, bool onlyIfOpening);

    /// Opens the effect layout with the given index and synchronises its loop animation with the
    /// loop animation of @a other, if any.
    /// The body (0x7100932fa8) has not been decompiled yet; only its signature is known.
    void openByIndex(s32 index, eui::LayoutEx* other, bool flag);

    /// @return whether the layout with the given index is opening or open.
    bool isOpenMaybe(s32 index) const;

    /// Moves the root pane of the layout with the given index under @a pane.
    void reparentLayoutRootPane(s32 index, nn::ui2d::Pane* pane);

    /// Closes both effect layouts.
    void closeBoth();

private:
    eui::LayoutEx* mSmokeLayout = nullptr;  // 0x08
    eui::LayoutEx* mElectLayout = nullptr;  // 0x10
};
KSYS_CHECK_SIZE_NX150(ItemIconSmokeElectPairMaybe, 0x18);

}  // namespace uking::ui
