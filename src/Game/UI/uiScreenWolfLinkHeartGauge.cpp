#include "Game/UI/uiScreenWolfLinkHeartGauge.h"

#include <math/seadMathCalcCommon.h>

#include "Game/UI/uiHeartDisplayMgr.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("WolfLinkHeartGauge_00");

ScreenWolfLinkHeartGauge::ScreenWolfLinkHeartGauge() {
    mHeartGauge = nullptr;
}

ScreenWolfLinkHeartGauge::~ScreenWolfLinkHeartGauge() = default;

const char* ScreenWolfLinkHeartGauge::getLayoutName_() const {
    return sLayoutName.cstr();
}

void ScreenWolfLinkHeartGauge::initializeImpl(sead::Heap* heap) {
    eui::LayoutEx* parts = findPartsLayout_("Pa_HeartGauge_00");
    if (!parts)
        return;

    mHeartGauge = new (heap) HeartGauge();
    if (!mHeartGauge)
        return;

    mHeartGauge->init(parts, true);
    mHeartGauge->setAnimEnabled(true);
}

void ScreenWolfLinkHeartGauge::onUpdate() {
    if (!mHeartGauge)
        return;

    HeartDisplayMgr* mgr = HeartDisplayMgr::instance();
    mHeartGauge->setTargetValue(lifeToHeartCount(mgr->mLife));
    if (mgr->mAnimFlags & 6)
        mHeartGauge->playDamageAnim();
    if ((mgr->mAnimFlags & 1) && !mHeartGauge->isPinchAnimPlaying())
        playHeartGaugePinchAnim(mHeartGauge);

    mHeartGauge->update(getAnimationStep_());
}

void ScreenWolfLinkHeartGauge::refreshHearts() {
    if (!mHeartGauge)
        return;

    mHeartGauge->setTargetValue(lifeToHeartCount(HeartDisplayMgr::instance()->mLife));
    mHeartGauge->setDisplayedValue(mHeartGauge->getTargetValue());

    const s32 max_hearts = calcHeartCountFromQuarterLife(HeartDisplayMgr::instance()->mMaxLife);
    const s32 display_max_hearts = sead::Mathi::min(max_hearts, 20);
    mHeartGauge->setMaxHearts(display_max_hearts, false);
}

void ScreenWolfLinkHeartGauge::stopHeartUpSound() {
    if (mHeartGauge)
        mHeartGauge->stopHeartUpSoundIfPlaying();
}

bool ScreenWolfLinkHeartGauge::isPlayPartsInOut_() const {
    return true;
}

}  // namespace uking::ui
