#include "Game/UI/uiItemSlotPart.h"

#include "KingSystem/System/UI/euiAnimButton.h"

namespace uking::ui {

ItemSlotPart::ItemSlotPart() = default;

ItemSlotPart::~ItemSlotPart() = default;

void ItemSlotPart::playHasItemAnim() {
    if (!mBornAnim)
        return;

    if (mBornAnim->mFrame != static_cast<f32>(mBornAnim->GetFrameSize()))
        mBornAnim->StopAtMax();
    if (mBornOutAnim)
        mBornOutAnim->StopAtMax();
}

void ItemSlotPart::playNoItemAnim() {
    if (!mBornAnim)
        return;

    if (mBornAnim->mFrame != 0.0f)
        mBornAnim->StopAtMin();
    if (mBornOutAnim)
        mBornOutAnim->StopAtMax();

    // Born is created only after the slot has been bound to its button.
    mButton->SetActive(false);
}

void ItemSlotPart::clear() {
    if (mCheckAnim && mCheckAnim->mFrame != 0.0f)
        mCheckAnim->StopAtMin();
    if (mNumOffAnim && mNumOffAnim->mFrame != 0.0f)
        mNumOffAnim->StopAtMin();

    setDurabilityIconAnimState(&mDurabilityIcon, -1);
    mSpIcon.close();
    mParamPart.setValue(-1, 0, 0);
}

// NON_MATCHING: the compiler hoists the frame load above the equipped test and shares it
// between the comparisons against zero and the last frame.
void ItemSlotPart::setEquippedMark(bool equipped, bool animate) {
    if (!mCheckAnim)
        return;

    if (equipped) {
        if (mCheckAnim->mFrame == static_cast<f32>(mCheckAnim->GetFrameSize()))
            return;
        if (animate)
            mCheckAnim->PlayAuto(1.0f);
        else
            mCheckAnim->StopAtMax();
    } else {
        if (mCheckAnim->mFrame == 0.0f)
            return;
        if (animate)
            mCheckAnim->PlayAuto(-1.0f);
        else
            mCheckAnim->StopAtMin();
    }
}

void ItemSlotPart::playStockUpgradeAnim() {
    if (mBornAnim)
        mBornAnim->PlayAuto(1.0f);
}

bool ItemSlotPart::isStockUpgradeAnimDone() const {
    return mBornAnim && mBornAnim->mFrame == static_cast<f32>(mBornAnim->GetFrameSize());
}

}  // namespace uking::ui
