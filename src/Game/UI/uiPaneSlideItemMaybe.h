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
    virtual ~PaneSlideItemMaybe();
    virtual void setPaneTranslateWithOffset(const sead::Vector2f& pos,
                                            const sead::Vector2f& offset);

    PaneSlideGroupMaybe* mGroup;  // 0x08

    nn::ui2d::Pane* mPane;  // 0x10

    sead::Vector2f mBaseTranslate;  // 0x18
    sead::Vector2f mTranslate;      // 0x20

    u8 _28[0x18];  // 0x28
};
KSYS_CHECK_SIZE_NX150(PaneSlideItemMaybe, 0x40);

}  // namespace uking::ui
