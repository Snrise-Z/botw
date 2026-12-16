#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiItemBreakNewAnimPart.h"
#include "Game/UI/uiItemIconSmokeElectPairMaybe.h"
#include "Game/UI/uiItemParamPart.h"
#include "Game/UI/uiItemSpIconPart.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class Material;
}

namespace uking::ui {

/// The icon, the arrow count and the equipment state of a D-pad shortcut slot.
class ShortCutItemIconPart {
public:
    ShortCutItemIconPart();
    virtual ~ShortCutItemIconPart();

    void init(eui::LayoutEx* layout);

    /// Selects the state of the durability icon animations of the icon-now part.
    void setIconNowAnimState(s32 state);
    /// Same as setIconNowAnimState, but the "BreakLoop" animation starts at @a frame.
    void setIconNowAnimStateWithRate(s32 state, f32 frame);

    /// Moves the "EquipOff" animation to its first or last frame.
    void setEquipOffAnim(bool equip_off);

    /// Shows @a num as the arrow count, hiding the "NumOff" animation first if needed.
    void setBowNumText(s32 num);
    /// Hides the "NumOff" animation if it is visible.
    void resetNumOffAnim();

    void setSpIconFrame(f32 frame);
    void closeSpIcon();

    void setParamValue(s32 value, s32 number, s32 mode);
    void clearParam();

    /// Starts or stops the looping "BombLoop" animation.
    void setBombLoopAnim(bool play);
    /// Same as setBombLoopAnim, but the "BombLoop" animation starts at @a frame.
    void setBombLoopAnimAtFrame(f32 frame, bool play);

    void setCategoryIconFrame(u32 frame);

    /// @return the material of the "P_Icon_00" pane, or null if there is none.
    nn::ui2d::Material* getIconNowPaneMaterial();
    /// @return the frame of the "BombLoop" animation, or 0 if it is not playing.
    f32 getBombLoopAnimFrameMaybe() const;
    /// @return the frame of the "New" durability animation, or 0 if it is not playing.
    f32 getIconNowAnimFrameMaybe();
    /// @return the smoke layout for index 0 or the electric layout for index 1, or null if the
    /// layout is not opening or open.
    eui::LayoutEx* getOpenEffectLayoutMaybe(s32 index);

private:
    friend class ShortCutListItem;

    eui::LayoutEx* mLayout = nullptr;            // 0x08
    eui::Animator* mEquipOffAnim = nullptr;      // 0x10
    eui::Animator* mNumOffAnim = nullptr;        // 0x18
    eui::Animator* mBombLoopAnim = nullptr;      // 0x20
    eui::Animator* mCategoryIconAnim = nullptr;  // 0x28
    ItemBreakNewAnimPart mIconNow;               // 0x30
    ItemSpIconPart mSpIcon;                      // 0x50
    ItemParamPart mParamPart;                    // 0x68
    ItemIconSmokeElectPairMaybe mEffectPair;     // 0x90
};
KSYS_CHECK_SIZE_NX150(ShortCutItemIconPart, 0xa8);

}  // namespace uking::ui
