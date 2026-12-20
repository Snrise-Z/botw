#include "Game/UI/uiScreenKologNum.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlagNames.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"

/// Reads the game-data flag with the given name into @a value and returns whether the flag was
/// copied. Undecompiled helper shared by the UI screens.
bool getFlagInt(s32* value, const sead::SafeString& name);

namespace uking::ui {

static const sead::SafeString sLayoutName("KologNum_00");

ksys::frm::State<ScreenKologNum> sStateKologNumInit("ksys::ui::ScreenBaseEx::StateID_Init",
                                                    &ScreenKologNum::initEnter,
                                                    &ScreenKologNum::initRun,
                                                    &ScreenKologNum::initLeave,
                                                    &ScreenKologNum::initReceiveMessage);
ksys::frm::State<ScreenKologNum> sStateKologNumWait("::StateID_Wait", &ScreenKologNum::waitEnter,
                                                    &ScreenKologNum::waitRun,
                                                    &ScreenKologNum::waitLeave,
                                                    &ScreenKologNum::waitReceiveMessage);
ksys::frm::State<ScreenKologNum> sStateKologNumNumCount("::StateID_NumCount",
                                                        &ScreenKologNum::numCountEnter,
                                                        &ScreenKologNum::numCountRun,
                                                        &ScreenKologNum::numCountLeave,
                                                        &ScreenKologNum::numCountReceiveMessage);
ksys::frm::State<ScreenKologNum>
    sStateKologNumAppearCount("::StateID_AppearCount", &ScreenKologNum::appearCountEnter,
                              &ScreenKologNum::appearCountRun, &ScreenKologNum::appearCountLeave,
                              &ScreenKologNum::appearCountReceiveMessage);

ScreenKologNum::ScreenKologNum() : mTimer(1.0f) {}

ScreenKologNum::~ScreenKologNum() {}

// NON_MATCHING: codegen only; the static layout name sits at a different offset inside the
// translation unit's static data, so its address is materialised differently; the string that is
// returned is the same.
const char* ScreenKologNum::getLayoutName_() const {
    return sLayoutName.cstr();
}

// NON_MATCHING: codegen only; the address of the ghost part is materialised before the parts
// layout lookup and the layout/parts values are assigned to their registers the other way round,
// but the same calls are made.
void ScreenKologNum::initializeImpl(sead::Heap* heap) {
    initDurationTimerSeconds(&mTimer, 5.0f);

    mMessageTransceiver.setInitialState(&sStateKologNumInit);

    eui::LayoutEx* parts = findPartsLayout_("Pa_PlusMinus_00");
    nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName("T_Num_00", true);
    mGhostPart.init(parts, nn::ui2d::DynamicCast<eui::TextBoxEx*>(pane));

    mGhostPart.setFlashAnimator(mLayout->tryCreateAnimatorAuto("Flash", false));
}

void ScreenKologNum::onUpdate() {
    if (!isOpened() || !isOtherCounterScreenOpenMaybe(mScreenId)) {
        mMessageTransceiver.run();
        return;
    }

    if (mOpenState == 0 || mOpenState == 3)
        return;

    const s32 count = ksys::gdt::getFlag_KorokNutsNum(false);
    mTargetCount = count;
    mCurrentCount = count;
    setCounterNumberStringWithRoll(mLayout, "T_Num_00", count, 0, 0);
    close(static_cast<eui::Screen::CloseOption>(-1));
}

void ScreenKologNum::appearNum(s32 mode) {
    if (mCurrentCount == 0)
        mCurrentCount = ksys::gdt::getFlag_KorokNutsNum(false);

    mMode = mode;
    open(static_cast<eui::Screen::OpenOption>(1));
}

bool ScreenKologNum::disappearNum() {
    if (mMode != 0)
        return false;

    if (mIsActive || mMessageTransceiver.getState()->getId() ==
                         static_cast<ksys::frm::StateBase*>(&sStateKologNumNumCount)->getId()) {
        mMode = 1;
        return false;
    }

    close(static_cast<eui::Screen::CloseOption>(-1));
    return true;
}

bool ScreenKologNum::isBusy() {
    if (mIsActive)
        return true;

    return mMessageTransceiver.getState()->getId() ==
           static_cast<ksys::frm::StateBase*>(&sStateKologNumNumCount)->getId();
}

void ScreenKologNum::open() {
    if (mMode != 2) {
        mIsActive = true;

        if (mOpenState != 0 && mOpenState != 3)
            return;

        if (mCurrentCount == 0)
            mCurrentCount = ksys::gdt::getFlag_KorokNutsNum(false);

        mMode = 0;
    }

    open(static_cast<eui::Screen::OpenOption>(1));
}

void ScreenKologNum::setupGetDemoMode(s32 count) {
    mMode = 2;
    const s32 base = ksys::gdt::getFlag_KorokNutsNum(false);
    mCurrentCount = base;
    mTargetCount = base + count;
}

void ScreenKologNum::onOpenStart() {
    setCounterNumberStringWithRoll(mLayout, "T_Num_00", mCurrentCount, 0, 0);
    mGhostPart.resetGhost();
}

void ScreenKologNum::onOpenEnd() {
    if (mMode == 1) {
        mTargetCount = ksys::gdt::getFlag_KorokNutsNum(false);
        mMessageTransceiver.changeState(&sStateKologNumNumCount);
    } else if (mMode == 2) {
        mMessageTransceiver.changeState(&sStateKologNumNumCount);
    } else {
        mMessageTransceiver.changeState(&sStateKologNumWait);
    }
}

void ScreenKologNum::onCloseStart() {
    mMessageTransceiver.changeState(&sStateKologNumInit);
}

void ScreenKologNum::initEnter() {
    mCurrentCount = 0;
    mMode = -1;
}

void ScreenKologNum::initRun() {}

void ScreenKologNum::initLeave() {}

bool ScreenKologNum::initReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenKologNum::waitEnter() {}

void ScreenKologNum::waitRun() {
    const s32 count = ksys::gdt::getFlag_KorokNutsNum(false);
    mTargetCount = count;

    if (mMode == 0 && !mIsActive)
        return;

    if (mCurrentCount != count)
        mMessageTransceiver.changeState(&sStateKologNumNumCount);
}

void ScreenKologNum::waitLeave() {
    mIsActive = false;
}

bool ScreenKologNum::waitReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenKologNum::numCountEnter() {
    if (mMode == 2) {
        if (mTargetCount == mCurrentCount)
            return;

        if (mGhostPart.getFlashAnimator())
            mGhostPart.getFlashAnimator()->PlayAuto(1.0f);
    } else {
        mGhostPart.setCountDiff(mTargetCount - mCurrentCount);
    }
}

// NON_MATCHING: codegen only; the direction of the audio-cue branches is inverted and the mode
// checks of the final state selection are ordered the other way round, but the same calls and
// comparisons are made.
void ScreenKologNum::numCountRun() {
    if (mMode != 2) {
        const s32 prev_target = mTargetCount;
        if (getFlagInt(&mTargetCount, sead::SafeString(ksys::gdt::flagname::KorokNutsNum())))
            mGhostPart.setCountDiff(mTargetCount - prev_target);
    }

    if (mAnimFlags & AnimFlag_OpenEnded)
        return;

    mGhostPart.update();

    const s32 prev_current = mCurrentCount;
    const s32 target = mTargetCount;
    const s32 step = getNumberCountUpStep(prev_current, target);
    mCurrentCount += step;
    setCounterNumberStringWithRoll(mLayout, "T_Num_00", mCurrentCount, mTargetCount, step);

    if (mCurrentCount == mTargetCount) {
        if (prev_current >= target)
            invokeSoundLink2Event_("mc_CountDownKorogNutEnd");
        else
            invokeSoundLink2Event_("mc_CountUpKorogNutEnd");

        if (mMode == 2)
            mMode = 1;

        if (mMode == 1)
            mMessageTransceiver.changeState(&sStateKologNumAppearCount);
        else
            mMessageTransceiver.changeState(&sStateKologNumWait);
    } else {
        if (prev_current >= target)
            invokeSoundLink2Event_("mc_CountDownKorogNut");
        else
            invokeSoundLink2Event_("mc_CountUpKorogNut");
    }
}

void ScreenKologNum::numCountLeave() {}

bool ScreenKologNum::numCountReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenKologNum::appearCountEnter() {
    initDurationTimerSeconds(&mTimer, 5.0f);
}

void ScreenKologNum::appearCountRun() {
    if (getFlagInt(&mTargetCount, sead::SafeString(ksys::gdt::flagname::KorokNutsNum()))) {
        mMessageTransceiver.changeState(&sStateKologNumNumCount);
        return;
    }

    if (updateDurationTimerAndCheckEnded(&mTimer))
        close(static_cast<eui::Screen::CloseOption>(-1));
}

void ScreenKologNum::appearCountLeave() {}

bool ScreenKologNum::appearCountReceiveMessage(const ksys::Message& message) {
    return false;
}

}  // namespace uking::ui
