#include "Game/UI/uiShortCutListItem.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiScreenMainShortCut.h"
#include "Game/UI/uiSlotIconInfo.h"
#include "KingSystem/Resource/resGameResourceSystem.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiScreenMgr.h"

namespace uking::ui {

ShortCutListItem::ShortCutListItem() {}

ShortCutListItem::~ShortCutListItem() {}

void ShortCutListItem::init(sead::Heap* heap) {
    initIconTextureSlotsMaybe(&mTextureSlots, heap, 0, 1, "ShortCutIconContent");

    if (!mLayout)
        return;

    mIconPart.init(mLayout);
    mTextureSlots.setIconSlotMaterial(0, mIconPart.getIconNowPaneMaterial(), true);
    mTextureSlots.setIconSlotAnimator(0, mIconPart.mIconNow.mLayout, "PicLoad");
}

void ShortCutListItem::update() {
    mTextureSlots.updateLoads();

    if (!mButton)
        return;

    if (isCursorOn()) {
        if (!mButton->IsActive() || mIsButtonOn)
            return;

        mIsButtonOn = true;
        mButton->On();
    } else {
        if (!mIsButtonOn)
            return;

        mIsButtonOn = false;
        mButton->Off();
    }
}

void ShortCutListItem::refresh() {
    updateSlotIcon();
}

// NON_MATCHING: codegen only: the compiler computes the address of the empty
// ScopedCompactionPauser local for its constructor and destructor calls, which the original does
// not; the calls, their order and their effects are identical.
void ShortCutListItem::updateSlotIcon() {
    if (!mLayout)
        return;

    auto* screen =
        sead::DynamicCast<ScreenMainShortCut>(eui::ScreenMgr::instance()->getScreen(0x2d));
    if (!screen)
        return;

    SlotIconInfo info;
    const bool has_icon = screen->getSlotIconInfo(getIndexInList(), &info);

    if (info.mSuppressIconUpdate) {
        if (!has_icon)
            return;

        mIconPart.setEquipOffAnim(info.mEquipOff);
        return;
    }

    if (has_icon) {
        mIconPart.setIconNowAnimStateWithRate(info.mIconNowAnimState, info.mIconNowAnimFrame);

        if (info.mIconTextureName.isEmpty()) {
            mTextureSlots.releaseSlot(0);
        } else {
            ksys::res::ScopedCompactionPauser pauser;
            mTextureSlots.requestSlotLoad(info.mIconTextureName, 0);
        }

        if (info.mArrowCount >= 0)
            mIconPart.setBowNumText(info.mArrowCount);
        else
            mIconPart.resetNumOffAnim();

        mIconPart.setEquipOffAnim(info.mEquipOff);
        mIconPart.setSpIconFrame(info.mSpIconFrame);

        if (info.mPlayBombLoop)
            mIconPart.setBombLoopAnimAtFrame(info.mBombLoopFrame, true);
        else
            mIconPart.setBombLoopAnim(false);

        mIconPart.setParamValue(info.mParamValue, info.mParamNumber, info.mParamMode);
        mIconPart.setCategoryIconFrame(info.mCategoryIconFrame);

        // The effect layout of the slot is opened on top of a neighbouring slot's layout.
        if (info.mEffectIndex != 2) {
            mIconPart.mEffectPair.openByIndex(info.mEffectIndex, info.mEffectSyncLayout, false);
            return;
        }
    } else {
        mTextureSlots.releaseSlot(0);
        mIconPart.setIconNowAnimState(-1);
        mIconPart.setEquipOffAnim(false);
        mIconPart.resetNumOffAnim();
        mIconPart.closeSpIcon();
        mIconPart.clearParam();
        mIconPart.setBombLoopAnim(false);
        mIconPart.setCategoryIconFrame(info.mCategoryIconFrame);
    }

    // The slot does not show an effect, so make sure both effect layouts are closed.
    mIconPart.mEffectPair.closeBoth();
}

void ShortCutListItem::releaseContent() {
    mTextureSlots.releaseSlot(0);
}

void ShortCutListItem::onEnterView() {
    updateSlotIcon();
    mButton->ForceOff();
    mIsButtonOn = false;
}

void ShortCutListItem::onLeaveView() {
    mTextureSlots.releaseSlot(0);
}

void ShortCutListItem::onCloseEnd() {
    mIconPart.mEffectPair.closeBoth();
}

}  // namespace uking::ui
