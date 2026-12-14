#include "Game/UI/uiMapStampButtonEntry.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiUniteButton.h"

namespace uking::ui {

MapStampButtonEntry::Names MapStampButtonEntry::sNames{
    {}, sead::SafeString("TexPattern"), 1, &sNames.mAnimName};

MapStampButtonEntry::MapStampButtonEntry() {}

MapStampButtonEntry::~MapStampButtonEntry() {}

// NON_MATCHING: instruction scheduling differs: the compiler reorders the load of the stamp index
// relative to the animator store and call; the values and calls are identical.
void MapStampButtonEntry::setButton(eui::UniteButton* button) {
    mButton = button;
    if (button)
        mLayout = button->getLayout();

    eui::Animator* animator;
    if (mLayout) {
        animator = mLayout->createAnimatorAuto(sNames.mAnimNamePtr->cstr(), false);
        mAnimator = animator;
        if (mIndex < 0)
            return;
    } else {
        animator = mAnimator;
        if (mIndex < 0)
            return;
    }

    if (!animator)
        return;

    const f32 frame = mIndex;
    if (!(animator->GetFrameSize() < frame))
        animator->Stop(frame);
}

bool MapStampButtonEntry::isPlaceInGroup0Or2() const {
    return MapAppDataMgr::instance()->isPlaceIndexInGroup0(mIndex);
}

bool MapStampButtonEntry::isPlaceInGroup1() const {
    return MapAppDataMgr::instance()->isPlaceIndexInGroup1(mIndex);
}

s32 MapStampButtonEntry::getIndex() const {
    return mIndex;
}

void MapStampButtonEntry::setIndex(s32 index) {
    mIndex = index;
}

}  // namespace uking::ui
