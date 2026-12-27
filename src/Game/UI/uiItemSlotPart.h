#pragma once

#include "Game/UI/uiItemBreakNewAnimPart.h"
#include "Game/UI/uiItemParamPart.h"
#include "Game/UI/uiItemSpIconPart.h"

namespace eui {
class AnimButton;
class Animator;
}  // namespace eui

namespace uking::ui {

/// An inventory slot shared by the pouch pages and the shop's twenty-item list.
class ItemSlotPart {
public:
    ItemSlotPart();
    virtual ~ItemSlotPart();

    void playHasItemAnim();
    void playNoItemAnim();
    void clear();
    void setEquippedMark(bool equipped, bool animate);
    void playStockUpgradeAnim();
    bool isStockUpgradeAnimDone() const;

private:
    eui::AnimButton* mButton = nullptr;     // 0x08
    eui::Animator* mCheckAnim = nullptr;    // 0x10
    eui::Animator* mNumOffAnim = nullptr;   // 0x18
    eui::Animator* mBornAnim = nullptr;     // 0x20
    eui::Animator* mBornOutAnim = nullptr;  // 0x28
    ItemBreakNewAnimPart mDurabilityIcon;   // 0x30
    ItemSpIconPart mSpIcon;                 // 0x50
    ItemParamPart mParamPart;               // 0x68
};
KSYS_CHECK_SIZE_NX150(ItemSlotPart, 0x90);

}  // namespace uking::ui
