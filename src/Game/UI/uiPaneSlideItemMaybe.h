#pragma once

#include <basis/seadTypes.h>
#include <math/seadVector.h>
#include "KingSystem/Utils/Types.h"

namespace nn::ui2d {
class Pane;
}

namespace uking::ui {

class PaneSlideGroupMaybe;

/// A single pane that is animated by a PaneSlideGroupMaybe.
/// Declared here for the members that the group uses; the implementation is not decompiled yet.
class PaneSlideItemMaybe {
public:
    PaneSlideItemMaybe();
    virtual ~PaneSlideItemMaybe();

    virtual void setPaneTranslateWithOffset(const sead::Vector2f& pos,
                                            const sead::Vector2f& offset);

    /// Clamps the group's slide target so that this pane stays inside the group's rectangle.
    /// If @a reset is true the group snaps to the clamped target and its spring is cleared.
    void clampSlideTarget(bool reset);

    PaneSlideGroupMaybe* mGroup;  // 0x08

    nn::ui2d::Pane* mPane;  // 0x10

    sead::Vector2f mBaseTranslate;  // 0x18
    sead::Vector2f mTranslate;      // 0x20
};
KSYS_CHECK_SIZE_NX150(PaneSlideItemMaybe, 0x28);

}  // namespace uking::ui
