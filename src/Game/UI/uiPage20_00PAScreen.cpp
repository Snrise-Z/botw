#include "Game/UI/uiPage20_00PAScreen.h"

#include "Game/UI/uiPauseMenuDataMgr.h"
#include "Game/UI/uiUtils.h"

namespace uking::ui {

void Page20_00PAScreen::resetPouchTabIndex() {
    mPouchTabIndex = -1;
}

void Page20_00PAScreen::setSlotHasItem(s32 slot, bool has_item) {
    if (has_item)
        mSlots[slot].playHasItemAnim();
    else
        mSlots[slot].playNoItemAnim();
}

// NON_MATCHING: In the loop that hides arrow marks the compiler splits the key-item and
// arrow tests and computes the slot address separately for the two paths.
void Page20_00PAScreen::refreshSlotEquippedMarks() {
    auto* mgr = PauseMenuDataMgr::instance();
    if (!mgr)
        return;

    const bool hide_arrows = getPouchTabCategory(mPouchTabIndex) == PouchCategory::Bow &&
                             getEquippedBowArrowName(nullptr);
    for (s32 i = 0; i < NumSlots; ++i) {
        if (mTabSlotIndices[i] == -1)
            continue;
        const auto* item = mgr->getItemAtTabSlot(mPouchTabIndex, mTabSlotIndices[i]);
        if (!item)
            continue;

        const auto type = item->getType();
        const bool can_mark =
            type != PouchItemType::KeyItem && !(hide_arrows && type == PouchItemType::Arrow);
        mSlots[i].setEquippedMark(can_mark && item->isEquipped(), true);
    }
}

inline bool Page20_00PAScreen::containsButtonTag(s32 tag) const {
    const s32 end = s32(u32(mFirstButtonTag) + NumSlots);
    return tag >= mFirstButtonTag && tag < end;
}

s32 Page20_00PAScreen::getLocalSlotIndex(s32 button_tag) const {
    return containsButtonTag(button_tag) ? button_tag - mFirstButtonTag : -1;
}

s32 Page20_00PAScreen::getTabSlotIndex(s32 button_tag) const {
    if (!containsButtonTag(button_tag))
        return -1;
    return mTabSlotIndices[button_tag - mFirstButtonTag];
}

void Page20_00PAScreen::setSlotButtonEnabled(s32 slot, bool disabled) {
    setPartButtonEnabled(&mSlots[slot], disabled, false);
}

void Page20_00PAScreen::setSlotEquippedMark(s32 slot, bool equipped) {
    mSlots[slot].setEquippedMark(equipped, true);
}

}  // namespace uking::ui
