#include "Game/UI/uiScreenMessageTipsRunTime.h"

#include <container/seadBuffer.h>

#include "Game/UI/uiManager.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiScreen.h"

namespace uking::ui {

static const sead::SafeString sLayoutName("MessageTipsRunTime_00");

static MessageTipsGuideEntry sGuideEntryArray[] = {
    {"0000", "GuideSPlus_GurdJust"},
    {"0001", "GuideSPlus_KaihiJust"},
    {"0003", "GuideS_HeadShoot"},
    {"0002", "GuideSPlus_Surfing"},
    {"0004", "GuideS_WarningGanbari"},
    {"0005", "GuideS_WarningCold"},
    {"0006", "GuideS_WarningHot"},
    {"0007", "GuideS_StealthAttack"},
    {"0008", "GuideS_WeaponDestruction"},
    {"0009", "GuideS_WeaponThrowAttack"},
    {"0010", "GuideS_WarningBurn"},
    {"0013", "GuideS_ClimbSlip"},
    {"0014", "GuideS_WeaponBurning"},
    {"0015", "GuideSPlus_Squat"},
    {"0017", "GuideS_WolfLead"},
    {"0016", "GuideS_SandSealError"},
    {"0018", "GuideS_Recipe"},
    {"0019", "GuideS_ElectricDamage"},
    {"0020", "GuideS_WarningColdLv2"},
    {"0021", "GuideS_WarningHotLv2"},
    {"0022", "GuideS_WarningBurnLv2"},
    {"0023", "GuideS_RelicControl"},
    {"0024", "GuideS_MotorcycleGasOff"},
};
static sead::Buffer<MessageTipsGuideEntry> sGuideEntries(sGuideEntryArray);

ScreenMessageTipsRunTime::ScreenMessageTipsRunTime() = default;

ScreenMessageTipsRunTime::~ScreenMessageTipsRunTime() = default;

// NON_MATCHING: the compiler reaches `sLayoutName` through a different address calculation than the
// original, which anchors it at the start of the translation unit's static data. The call and the
// returned string pointer are the same.
const char* ScreenMessageTipsRunTime::getLayoutName_() const {
    return sLayoutName.cstr();
}

ksys::ui::TagProcessor* ScreenMessageTipsRunTime::doCreateTagProcessor_(sead::Heap* heap) {
    return ksys::ui::ScreenBase::doCreateTagProcessor_(heap);
}

void ScreenMessageTipsRunTime::initializeImpl(sead::Heap* heap) {
    mGuideOnAnimator = mLayout->createAnimatorAuto("GuideOn", false);
    initDurationTimerSeconds(&mTimer, 6.0f);
}

// NON_MATCHING: `sGuideEntries` is reached through a different address calculation than in the
// original (see getLayoutName_); the bounds check and the entry accesses are the same.
void ScreenMessageTipsRunTime::onUpdate() {
    if (mCurrentTip == -1)
        return;

    if (isMainScreenGaugeHidden()) {
        close(static_cast<eui::Screen::CloseOption>(-4));
        mCurrentTip = -1;
        return;
    }

    if (mCurrentTip == -1)
        return;

    if (isOpened()) {
        if (updateDurationTimerAndCheckEnded(&mTimer))
            close(static_cast<eui::Screen::CloseOption>(-1));

        if (!mGuideSeenFlag && getDurationTimerProgressRate(&mTimer) >= 0.6666667f) {
            ksys::gdt::setBoolByKey(true, sGuideEntries[mCurrentTip].flag_name, false);

            if (mCurrentTip == 18)
                ksys::gdt::setBoolByKey(true, sGuideEntries[5].flag_name, false);
            else if (mCurrentTip == 19)
                ksys::gdt::setBoolByKey(true, sGuideEntries[6].flag_name, false);
            else if (mCurrentTip == 20)
                ksys::gdt::setBoolByKey(true, sGuideEntries[10].flag_name, false);

            mGuideSeenFlag = true;
        }
    }

    if (static_cast<u32>(mCurrentTip) <= 13 && ((0x200b >> (mCurrentTip & 0x3fff)) & 1))
        markGuideSeen();
}

void ScreenMessageTipsRunTime::onCloseEnd() {
    if (mDelayCounter == -1)
        mCurrentTip = -1;
}

void ScreenMessageTipsRunTime::updatePendingTip() {
    if (mPendingTip != -1) {
        if (mPendingTip != mCurrentTip) {
            mCurrentTip = mPendingTip;
            mCurrentTipFlag = mPendingTipFlag;
            mDelayCounter = 0;
        }

        mPendingTip = -1;
        mPendingTipFlag = false;
    }

    if (mCurrentTipFlag && isMainScreenGaugeHidden())
        return;

    if ((mFlags & 0x2) == 0)
        return;

    if (mDelayCounter == -1)
        return;

    ++mDelayCounter;
    if (mDelayCounter != 15)
        return;

    mDelayCounter = -1;
    mGuideSeenFlag = false;

    if (isMainScreenGaugeHidden()) {
        mCurrentTip = -1;
    } else {
        showTipAndMarkGuideSeen(mCurrentTip);

        if (mOpenState == 1 || mOpenState == 2)
            open(static_cast<eui::Screen::OpenOption>(2));
        else
            open(static_cast<eui::Screen::OpenOption>(1));
    }

    mCurrentTipFlag = false;
}

// NON_MATCHING: `sGuideEntries` is reached through a different address calculation than in the
// original (see getLayoutName_); the bounds check and the entry accesses are the same.
void ScreenMessageTipsRunTime::showTipAndMarkGuideSeen(s32 tip) {
    eui::MessageString message;
    getMessage(sead::SafeString("LayoutMsg/MessageTipsRunTime_00"), sGuideEntries[tip].message_id,
               message);
    setWidgetString_0(mLayout, "T_Text_00", message);

    if (static_cast<u32>(tip) <= 13 && ((0x200b >> (tip & 0x3fff)) & 1)) {
        markGuideSeen();
        if (mGuideOnAnimator)
            mGuideOnAnimator->StopAtMax();
    } else {
        if (mGuideOnAnimator)
            mGuideOnAnimator->StopAtMin();
    }

    resetDurationTimer(&mTimer);

    switch (tip) {
    case 0:
        ksys::gdt::setFlag_Guide_GurdJust(true, false);
        break;
    case 1:
        ksys::gdt::setFlag_Guide_BackStep(true, false);
        ksys::gdt::setFlag_Guide_SideStep(true, false);
        break;
    case 3:
        ksys::gdt::setFlag_Guide_Surfing(true, false);
        break;
    case 13:
        ksys::gdt::setFlag_Guide_Squat(true, false);
        break;
    }
}

}  // namespace uking::ui
