#include "Game/UI/uiScreenMainScreen.h"

#include "Game/UI/uiItemIconPart.h"
#include "Game/UI/uiMainScreenArrowPart.h"
#include "Game/UI/uiMainScreenMsgPart.h"
#include "Game/UI/uiMainScreenPlayerStatusUpPart.h"
#include "Game/UI/uiMainScreenScopePart.h"
#include "Game/UI/uiMainScreenSinJuPart.h"
#include "Game/UI/uiMainScreenTempMeterPart.h"
#include "Game/UI/uiMainScreenWeatherPart.h"
#include "Game/UI/uiPaSensorPart.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiTraceGaugeControl.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

/// The Divine Beasts' hero souls, ordered so that the icons can be sorted by actor sort key.
static HeroSoulInfo sHeroSoulInfoArray[4] = {
    {2, "Obj_HeroSoul_Rito"},
    {3, "Obj_HeroSoul_Gerudo"},
    {1, "Obj_HeroSoul_Zora"},
    {0, "Obj_HeroSoul_Goron"},
};
static HeroSoulInfo* sHeroSoulInfos = sHeroSoulInfoArray;
static s32 sHeroSoulInfoCount = 4;

__attribute__((always_inline)) static s32 compareHeroSoulInfos(const HeroSoulInfo* a,
                                                               const HeroSoulInfo* b) {
    if (!a || !b || !ksys::act::InfoData::instance())
        return 0;

    if (b->mName.isEmpty())
        return a->mName.isEmpty() ? 0 : -1;

    return ksys::act::InfoData::instance()->getSortKey(a->mName.cstr()) -
           ksys::act::InfoData::instance()->getSortKey(b->mName.cstr());
}

PartBase* ScreenMainScreen::getPartBase(s32 group, s32 index) {
    return nn::ui2d::DynamicCast<PartBase*>(getControlByGroupIndex(group, index));
}

// NON_MATCHING: the original reloads the hero soul table through a global pointer while ours folds
// it to the array's address; the compiler therefore builds a smaller stack frame and assigns
// different registers to `this` and the loop temporaries. The calls, field offsets and values are
// identical.
void ScreenMainScreen::initializeImpl(sead::Heap* heap) {
    mPosAnimator = mLayout->createAnimatorAuto("Pos", true);
    if (mPosAnimator)
        mPosAnimator->StopAtMin();

    mCenterHeartAnimator = mLayout->createAnimatorAuto("CenterHeart", true);
    if (mCenterHeartAnimator)
        mCenterHeartAnimator->StopAtMin();

    mDungeonAnimator = mLayout->createAnimatorAuto("Dungeon", true);
    if (mDungeonAnimator)
        mDungeonAnimator->StopAtMin();

    mProModeAnimator = mLayout->createAnimatorAuto("ProMode", true);
    if (mProModeAnimator)
        mProModeAnimator->Stop(getMainScreenOnOff() ? 1.0f : 0.0f);

    mArrowPart = getPart<MainScreenArrowPart>(0, 0);
    mScopePart = getPart<MainScreenScopePart>(1, 0);
    mMsgPart = getPart<MainScreenMsgPart>(2, 0);
    mThrowingPointerPart = getPartBase(3, 0);
    mPlayerStatusUpPart = getPart<MainScreenPlayerStatusUpPart>(4, 0);
    mItemIconPart = getPart<ItemIconPart>(5, 0);

    mHeartGauge.init(heap, findPartsLayout_("Pa_HeartGauge_00"));
    mHeartGauge.mInitialized = true;
    mHeartGaugePane = findPane_("Pa_HeartGauge_00");

    mTempMeterPart = getPart<MainScreenTempMeterPart>(6, 0);
    if (mTempMeterPart) {
        mTempMeterPart->initGaugePanes(findControlWithParentLayoutTyped<eui::TraceGaugeControl>(
                                           this, "Pa_Meter_00", "Pa_TempMeter_00"),
                                       findControlWithParentLayoutTyped<eui::TraceGaugeControl>(
                                           this, "Pa_Meter_01", "Pa_TempMeter_00"),
                                       true);
    }

    mTimePart = getPartBase(9, 0);

    mBossGaugeControl = findControlByNameTyped<eui::TraceGaugeControl>(this, "Pa_BossGauge_00");
    if (mBossGaugeControl) {
        mBossGaugeLayout = mBossGaugeControl->getLayout();
        if (mBossGaugeLayout) {
            mBossGaugeKoAnimator = mBossGaugeLayout->tryCreateAnimatorAuto("KO", true);
            mBossGaugeDamageAnimator = mBossGaugeLayout->tryCreateAnimatorAuto("Damage", true);
            if (mBossGaugeDamageAnimator)
                mBossGaugeDamageAnimator->StopAtMin();
            mBossGaugeHardModeAnimator =
                mBossGaugeLayout->tryCreateAnimatorAuto("HardModeColor", true);
            if (mBossGaugeHardModeAnimator)
                mBossGaugeHardModeAnimator->Stop(0.0f);
        }
    }

    mSoundGaugeLayout = findPartsLayout_("Pa_SoundGauge_00");
    if (mSoundGaugeLayout) {
        mSoundGaugeAnimator = mSoundGaugeLayout->tryCreateAnimatorAuto("Gauge", true);
        if (mSoundGaugeAnimator)
            mSoundGaugeAnimator->StopAtMin();

        if (nn::ui2d::Pane* pane =
                mSoundGaugeLayout->GetPane()->FindPaneByName("P_NoiseGauge_00", true))
            mNoiseGaugeMaterial0 = pane->GetMaterial(0);
        if (nn::ui2d::Pane* pane =
                mSoundGaugeLayout->GetPane()->FindPaneByName("P_NoiseGauge_01", true))
            mNoiseGaugeMaterial1 = pane->GetMaterial(0);
    }

    if (mArrowPart)
        mArrowPart->setArrowCount(0);

    mArrowPosPane = findPane_("N_ArrowPos_00");

    mLocationNameLayout = findPartsLayout_("Pa_LocationName_00");
    if (mLocationNameLayout)
        mLocationNameLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                true);
    mLocationNameSLayout = findPartsLayout_("Pa_LocationNameS_00");
    if (mLocationNameSLayout)
        mLocationNameSLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                 true);

    initDurationTimerSeconds(&mLocationNameTimer, 300.0f);
    initQuestNamePart();
    mAppGauge.init(mLayout, heap);

    mSensorPart = getPart<PaSensorPart>(7, 0);
    if (mSensorPart)
        mSensorPart->requestClose(false);
    mWeatherPart = getPart<MainScreenWeatherPart>(8, 0);
    if (mWeatherPart)
        mWeatherPart->requestClose(false);

    for (s32 i = 0; i < 4; ++i)
        mSinJuParts[i] = getPart<MainScreenSinJuPart>(11 + i, i);

    for (s32 i = 0; i < 4; ++i) {
        const s32 index = i < sHeroSoulInfoCount ? i : 0;
        mHeroSouls.pushBack(&sHeroSoulInfos[index]);
    }
    mHeroSouls.sort(&compareHeroSoulInfos);

    for (s32 i = 0; i < 4; ++i) {
        eui::Animator* animator =
            mSinJuParts[i]->getLayout()->createAnimatorAuto("DLCTexPattern", true);
        mSinJuAnimators[i] = animator;
        if (animator)
            animator->StopAtMin();
    }
}

}  // namespace uking::ui
