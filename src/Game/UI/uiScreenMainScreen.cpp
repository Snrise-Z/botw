#include "Game/UI/uiScreenMainScreen.h"

#include "Game/RuneMgr.h"
#include "Game/UI/uiItemIconPart.h"
#include "Game/UI/uiMainScreenArrowPart.h"
#include "Game/UI/uiMainScreenMsgPart.h"
#include "Game/UI/uiMainScreenPlayerStatusUpPart.h"
#include "Game/UI/uiMainScreenScopePart.h"
#include "Game/UI/uiMainScreenSinJuPart.h"
#include "Game/UI/uiMainScreenTempMeterPart.h"
#include "Game/UI/uiMainScreenWeatherPart.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiPaSensorPart.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiSheikSensorGaugeState.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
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

static const sead::SafeString sLayoutName("MainScreen_00");

__attribute__((always_inline)) static s32 compareHeroSoulInfos(const HeroSoulInfo* a,
                                                               const HeroSoulInfo* b) {
    if (!a || !b || !ksys::act::InfoData::instance())
        return 0;

    if (b->mName.isEmpty())
        return a->mName.isEmpty() ? 0 : -1;

    return ksys::act::InfoData::instance()->getSortKey(a->mName.cstr()) -
           ksys::act::InfoData::instance()->getSortKey(b->mName.cstr());
}

// NON_MATCHING: sead::FixedObjList puts its inline work buffer 4 bytes later than the original
// library did, so the list set-up uses different displacements; the compiler also keeps the string
// temporaries in different registers and merges some adjacent member stores. The members, their
// values and the construction order are otherwise the same.
ScreenMainScreen::ScreenMainScreen() : mHeroSouls(4, mHeroSoulsBuffer) {
    mLocationNameQueue.clear();
    mHeldLocationNames.clear();
    mShownLocationNames.clear();
}

ScreenMainScreen::~ScreenMainScreen() = default;

// NON_MATCHING: in the original the static layout name is part of the translation unit's static
// data block (at +0x148), while here it is a standalone file-static, so the computed base address
// of the static differs; the body itself is the same.
const char* ScreenMainScreen::getLayoutName_() const {
    return sLayoutName.cstr();
}

PartBase* ScreenMainScreen::getPartBase(s32 group, s32 index) {
    return nn::ui2d::DynamicCast<PartBase*>(getControlByGroupIndex(group, index));
}

void ScreenMainScreen::setArrowCount(s32 count) {
    if (mArrowPart)
        mArrowPart->setArrowCount(count);
}

void ScreenMainScreen::onUnload() {
    mFilterQueuedLocationNames = false;
}

void ScreenMainScreen::onStageLoaded() {}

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

void ScreenMainScreen::initQuestNamePart() {
    mQuestNameLayout = findPartsLayout_("Pa_QuestName_00");
    if (!mQuestNameLayout)
        return;

    mQuestNameLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);

    mQuestNameStateAnimator = mQuestNameLayout->tryCreateAnimatorAuto("State", false);
    if (mQuestNameStateAnimator)
        mQuestNameStateAnimator->StopAtMin();

    mQuestNameCategoryAnimator = mQuestNameLayout->tryCreateAnimatorAuto("Category", false);
    if (mQuestNameCategoryAnimator)
        mQuestNameCategoryAnimator->StopAtMin();

    mQuestNameCheckAnimator = mQuestNameLayout->tryCreateAnimatorAuto("Check", false);
    if (mQuestNameCheckAnimator)
        mQuestNameCheckAnimator->StopAtMin();

    mQuestNameOpened = false;
}

// NON_MATCHING: the compiler assigns the string temporaries to different registers and copies the
// five leading fields as two wider stores instead of one store per field; the values, the copy
// order and the calls are identical.
void ScreenMainScreen::resetBossGaugeInfo() {
    if (mBossGaugeControl) {
        mBossGaugeControl->setGaugeValue(100.0f);
        mBossGaugeControl->setTracingValue(100.0f);
    }

    mBossGaugeInfo = BossGaugeInfo();

    for (s32 i = 0; i < 6; ++i)
        mBossGaugeEntries[i] = {-1, 0x7fffffff};

    mBossGaugeShownId = -1;
    mBossGaugeVisible = false;
}

void ScreenMainScreen::onInitBeforeStageGen() {
    Manager* manager = Manager::instance();
    if (manager->mState == 5 && manager->mSubState == 7)
        mFilterQueuedLocationNames = true;

    mLocationNameText.clear();
    resetDurationTimer(&mLocationNameTimer);

    mLocationNameQueue.clear();
    mHeldLocationNames.clear();
    mShownLocationNames.clear();

    resetBossGaugeInfo();

    if (mLocationNameLayout)
        mLocationNameLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                true);
    if (mLocationNameSLayout)
        mLocationNameSLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                 true);
    if (mQuestNameLayout)
        mQuestNameLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
}

void ScreenMainScreen::onStageChange() {
    if (mDungeonAnimator && !isMainScreenGaugeHidden()) {
        s32 frame = 0;
        switch (Manager::instance()->mState) {
        case 5:
            if (ksys::gdt::getFlag_IsInHyruleCastleArea() || isCameraMode(1) ||
                getMainScreenOnOff())
                frame = 2;
            break;
        case 6:
        case 7:
            frame = 1;
            break;
        default:
            if (Manager::instance()->mState < 5)
                frame = 2;
            break;
        }

        if (mDungeonAnimator && mDungeonAnimFrame != frame) {
            mDungeonAnimFrame = frame;
            mDungeonAnimator->Stop(static_cast<f32>(frame));
        }
    }

    if (getMainScreenOnOff())
        mHeroSoulIconsDirty = true;
}

void ScreenMainScreen::onOpenStart() {
    if (mSensorPart) {
        if (isSheikSensorAvailableGlobal(SheikSensorGaugeState::instance()) &&
            isSheikSensorSearchEnabledGlobal(SheikSensorGaugeState::instance()))
            mSensorPart->requestOpen(true);
        else
            mSensorPart->requestClose(false);
    }

    if (mLocationNameLayout)
        mLocationNameLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                true);
    if (mLocationNameSLayout)
        mLocationNameSLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1),
                                                 true);

    if (isDurationTimerFinished(&mQuestNameTimer) && mQuestNameLayout)
        mQuestNameLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
}

void ScreenMainScreen::onStageUnload() {
    if (mAppGauge.mHandle) {
        mAppGauge.mHandle->requestUnload();
        const auto texture_info = &mAppGauge.mTextureInfo;
        if (mAppGauge.mMaterial0)
            materialTexMap(mAppGauge.mMaterial0)->mTexture = texture_info;
        if (mAppGauge.mMaterial1)
            materialTexMap(mAppGauge.mMaterial1)->mTexture = texture_info;
    }

    mAppGauge.mCurrentItem = -1;
    mAppGauge.mPrevItem = -1;
    mAppGauge.mState = -1;
    mAppGauge.mPrevState = -1;
}

}  // namespace uking::ui
