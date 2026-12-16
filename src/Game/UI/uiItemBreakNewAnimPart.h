#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Material;
}

namespace uking::ui {

/// The "BreakLoop" and "New" animations of a weapon's durability icon.
class ItemBreakNewAnimPart {
public:
    ItemBreakNewAnimPart();
    virtual ~ItemBreakNewAnimPart();

    /// Looks up the two durability animations in the given parts layout.
    /// The body (0x71009b14f8) has not been decompiled yet; only its signature is known.
    void init(eui::LayoutEx* layout);

private:
    friend class ShortCutListItem;

    eui::LayoutEx* mLayout = nullptr;         // 0x08
    eui::Animator* mBreakLoopAnim = nullptr;  // 0x10
    eui::Animator* mNewAnim = nullptr;        // 0x18
};
KSYS_CHECK_SIZE_NX150(ItemBreakNewAnimPart, 0x20);

/// Selects the state of the durability icon animations of @a part.
/// The body (0x71009b1578) has not been decompiled yet; only its signature is known.
void setDurabilityIconAnimState(ItemBreakNewAnimPart* part, s32 state);

/// Same as setDurabilityIconAnimState, but the "BreakLoop" animation starts at @a frame.
/// The body (0x71009b163c) has not been decompiled yet; only its signature is known.
void setDurabilityIconAnimStateFromFrameMaybe(ItemBreakNewAnimPart* part, s32 state, f32 frame);

/// @return the frame of the "New" durability animation, or 0 if it is not playing.
/// The body (0x71009b1784) has not been decompiled yet; only its signature is known.
f32 getDurabilityIconAnimFrameMaybe(ItemBreakNewAnimPart* part);

/// @return the material of the "P_Icon_00" pane, or null if there is none.
/// The body (0x71009b1738) has not been decompiled yet; only its signature is known.
nn::ui2d::Material* getItemIconPaneMaterial(ItemBreakNewAnimPart* part);

}  // namespace uking::ui
