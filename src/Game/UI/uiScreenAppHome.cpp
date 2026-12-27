#include "Game/UI/uiScreenAppHome.h"

#include "Game/UI/uiManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

void ScreenAppHome::openAndClearIsDownloadDemo(bool download_demo) {
    mIsDownloadDemo = download_demo;
    constexpr auto anim = static_cast<eui::LayoutEx::OpenAnim>(1);
    if (download_demo) {
        if (mScanningLine)
            mScanningLine->startAnimOpenImpl_(false, anim, true);
        if (mDemoIn)
            mDemoIn->PlayAuto(1.0f);
        ksys::gdt::setFlag_IsDownloadDemo(false);
    } else {
        if (mScanningLine) {
            mScanningLine->startAnimOpenImpl_(false, anim, true);
            Manager::instance()->restoreScopeGuideValue(mScanningLine->mAnimatorLoop);
        }
        if (mLogoIn)
            mLogoIn->PlayAuto(1.0f);
    }
    open(static_cast<OpenOption>(1));
}

bool ScreenAppHome::isAppSlideSettled(f32 threshold) const {
    return mAppSlide.isPaneSlideGroupSettled(threshold);
}

const char* ScreenAppHome::getLayoutName_() const {
    return "AppHome_00";
}

}  // namespace uking::ui
