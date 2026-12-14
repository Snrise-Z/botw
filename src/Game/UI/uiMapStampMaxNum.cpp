#include "Game/UI/uiMapStampMaxNum.h"

#include "Game/UI/uiMapAppDataMgr.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

MapStampMaxNum::Names MapStampMaxNum::sNames = {
    {},
    sead::SafeString("Color"),
    1,
    &sNames.mAnimName,
    2,
    &sNames.mWidgetName0,
    sead::SafeString("T_Num_00"),
    sead::SafeString("T_Max_00"),
};

MapStampMaxNum::MapStampMaxNum() {}

MapStampMaxNum::~MapStampMaxNum() {}

void MapStampMaxNum::setup(eui::LayoutEx* layout) {
    mLayout = layout;
    if (layout)
        mAnimator = layout->createAnimatorAuto(sNames.mAnimNamePtr->cstr(), false);

    sead::FormatFixedSafeString<32> text("%d", MapAppDataMgr::instance()->getMarkerCapacity());

    const sead::SafeString* widget_name;
    if (sNames.mWidgetIndex > 1)
        widget_name = &sNames.mWidgetNames[1];
    else
        widget_name = &sNames.mWidgetNames[0];
    setWidgetString(mLayout, *widget_name, text);
}

// NON_MATCHING: the compiler hoists the frame load above the free-marker check; the values and
// calls are identical.
void MapStampMaxNum::update() {
    const s32 num_free = MapAppDataMgr::instance()->countFreeMarkers();

    if (num_free <= 0) {
        if (mAnimator->mFrame != f32(mAnimator->GetFrameSize()))
            mAnimator->StopAtMax();
    } else {
        if (mAnimator->mFrame != 0.0f)
            mAnimator->StopAtMin();
    }

    sead::FormatFixedSafeString<32> text("%d", num_free);
    setWidgetString(mLayout, sNames.mWidgetNames[0], text);
}

}  // namespace uking::ui
