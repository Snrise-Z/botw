#include "Game/UI/uiScreenAkashNum.h"

#include <math/seadMathCalcCommon.h>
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

static const sead::SafeString sLayoutName("AkashiNum_00");

ksys::frm::State<ScreenAkashNum> sStateAkashNumInit("ksys::ui::ScreenBaseEx::StateID_Init",
                                                    &ScreenAkashNum::initEnter,
                                                    &ScreenAkashNum::initRun,
                                                    &ScreenAkashNum::initLeave,
                                                    &ScreenAkashNum::initReceiveMessage);
ksys::frm::State<ScreenAkashNum> sStateAkashNumWait("::StateID_Wait", &ScreenAkashNum::waitEnter,
                                                    &ScreenAkashNum::waitRun,
                                                    &ScreenAkashNum::waitLeave,
                                                    &ScreenAkashNum::waitReceiveMessage);
ksys::frm::State<ScreenAkashNum> sStateAkashNumNumCount("::StateID_NumCount",
                                                        &ScreenAkashNum::numCountEnter,
                                                        &ScreenAkashNum::numCountRun,
                                                        &ScreenAkashNum::numCountLeave,
                                                        &ScreenAkashNum::numCountReceiveMessage);
ksys::frm::State<ScreenAkashNum>
    sStateAkashNumAppearCount("::StateID_AppearCount", &ScreenAkashNum::appearCountEnter,
                              &ScreenAkashNum::appearCountRun, &ScreenAkashNum::appearCountLeave,
                              &ScreenAkashNum::appearCountReceiveMessage);

// NON_MATCHING: codegen only; the base classes' incomplete virtual sets shift the secondary vtable
// group offsets, so the vtable stores use different constants while initialising the same fields.
ScreenAkashNum::ScreenAkashNum() : mTimer(1.0f) {}

// NON_MATCHING: codegen only; same secondary-vtable offset shift as the constructor, but the same
// members are destroyed in the same order.
ScreenAkashNum::~ScreenAkashNum() {}

// NON_MATCHING: codegen only; the static layout name sits at a different offset inside the
// translation unit's read-only data, so its address is materialised differently; the string that
// is returned is the same.
const char* ScreenAkashNum::getLayoutName_() const {
    return sLayoutName.cstr();
}

// NON_MATCHING: codegen only; the address of the ghost part is materialised before the parts
// layout lookup and the layout/parts registers are allocated the other way round, but the same
// calls are made.
void ScreenAkashNum::initializeImpl(sead::Heap* heap) {
    initDurationTimerSeconds(&mTimer, 5.0f);

    mMessageTransceiver.setInitialState(&sStateAkashNumInit);

    eui::LayoutEx* parts = findPartsLayout_("Pa_PlusMinus_00");
    nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName("T_Num_00", true);
    mGhostPart.init(parts, nn::ui2d::DynamicCast<eui::TextBoxEx*>(pane));

    mGhostPart.setFlashAnimator(mLayout->tryCreateAnimatorAuto("Flash", false));
}

void ScreenAkashNum::onUpdate() {
    if (!isOpened() || !isOtherCounterScreenOpenMaybe(mScreenId)) {
        mMessageTransceiver.run();
        return;
    }

    if (mOpenState == 0 || mOpenState == 3)
        return;

    const s32 count = ksys::gdt::getFlag_DungeonClearSealNum(false);
    mTargetCount = count;
    mCurrentCount = count;
    setCounterNumberStringWithRoll(mLayout, "T_Num_00", count, 0, 0);
    close(static_cast<eui::Screen::CloseOption>(-1));
}

void ScreenAkashNum::appearNum(s32 mode) {
    if (mCurrentCount == 0)
        mCurrentCount = ksys::gdt::getFlag_DungeonClearSealNum(false);

    mMode = mode;
    open(static_cast<eui::Screen::OpenOption>(1));
}

bool ScreenAkashNum::disappearNum() {
    if (mMode != 0)
        return false;

    if (mIsActive || mMessageTransceiver.getState()->getId() ==
                         static_cast<ksys::frm::StateBase*>(&sStateAkashNumNumCount)->getId()) {
        mMode = 1;
        return false;
    }

    close(static_cast<eui::Screen::CloseOption>(-1));
    return true;
}

bool ScreenAkashNum::isBusy() {
    if (mIsActive)
        return true;

    return mMessageTransceiver.getState()->getId() ==
           static_cast<ksys::frm::StateBase*>(&sStateAkashNumNumCount)->getId();
}

void ScreenAkashNum::setupGetDemoMode(s32 count) {
    mMode = 2;
    const s32 base = ksys::gdt::getFlag_DungeonClearSealNum(false);
    mCurrentCount = base;
    mTargetCount = base + count;
}

void ScreenAkashNum::open() {
    if (mMode != 2) {
        mIsActive = true;

        if (mOpenState != 0 && mOpenState != 3)
            return;

        if (mCurrentCount == 0)
            mCurrentCount = ksys::gdt::getFlag_DungeonClearSealNum(false);

        mMode = 0;
    }

    open(static_cast<eui::Screen::OpenOption>(1));
}

void ScreenAkashNum::onOpenStart() {
    setCounterNumberStringWithRoll(mLayout, "T_Num_00", mCurrentCount, 0, 0);
    mGhostPart.resetGhost();
}

void ScreenAkashNum::onOpenEnd() {
    if (mMode == 1) {
        mTargetCount = ksys::gdt::getFlag_DungeonClearSealNum(false);
        mMessageTransceiver.changeState(&sStateAkashNumNumCount);
    } else if (mMode == 2) {
        mMessageTransceiver.changeState(&sStateAkashNumNumCount);
    } else {
        mMessageTransceiver.changeState(&sStateAkashNumWait);
    }
}

void ScreenAkashNum::onCloseStart() {
    mMessageTransceiver.changeState(&sStateAkashNumInit);
}

void ScreenAkashNum::initEnter() {
    mCurrentCount = 0;
    mMode = -1;
}

void ScreenAkashNum::initRun() {}

void ScreenAkashNum::initLeave() {}

bool ScreenAkashNum::initReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenAkashNum::waitEnter() {}

void ScreenAkashNum::waitRun() {
    const s32 count = ksys::gdt::getFlag_DungeonClearSealNum(false);
    mTargetCount = count;

    if (mMode == 0 && !mIsActive)
        return;

    if (mCurrentCount != count)
        mMessageTransceiver.changeState(&sStateAkashNumNumCount);
}

void ScreenAkashNum::waitLeave() {
    mIsActive = false;
}

bool ScreenAkashNum::waitReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenAkashNum::numCountEnter() {
    const s32 diff = mTargetCount - mCurrentCount;
    if (diff == 0)
        return;

    if (sead::Mathi::abs(diff) >= 2) {
        mGhostPart.setCountDiff(diff);
    } else if (mGhostPart.getFlashAnimator()) {
        mGhostPart.getFlashAnimator()->PlayAuto(1.0f);
    }

    if (diff >= 1)
        invokeSoundLink2Event_("mc_CountUpAkashi");
    else
        invokeSoundLink2Event_("mc_CountDownAkashi");
}

// NON_MATCHING: codegen only; the final if/else chain that picks the next state machine state is
// laid out in the opposite order, but the conditions and calls are identical.
void ScreenAkashNum::numCountRun() {
    if (mMode != 2) {
        const s32 prev_count = mTargetCount;
        if (getFlagInt(&mTargetCount, sead::SafeString(ksys::gdt::flagname::DungeonClearSealNum())))
            mGhostPart.setCountDiff(mTargetCount - prev_count);
    }

    if (mAnimFlags & AnimFlag_OpenEnded)
        return;

    mGhostPart.update();

    const s32 step = getNumberCountUpStep(mCurrentCount, mTargetCount);
    mCurrentCount += step;
    setCounterNumberStringWithRoll(mLayout, "T_Num_00", mCurrentCount, mTargetCount, step);

    if (mCurrentCount != mTargetCount)
        return;

    if (mMode == 2) {
        mMode = 1;
        mMessageTransceiver.changeState(&sStateAkashNumAppearCount);
    } else if (mMode == 1) {
        mMessageTransceiver.changeState(&sStateAkashNumAppearCount);
    } else {
        mMessageTransceiver.changeState(&sStateAkashNumWait);
    }
}

void ScreenAkashNum::numCountLeave() {}

bool ScreenAkashNum::numCountReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenAkashNum::appearCountEnter() {
    initDurationTimerSeconds(&mTimer, 5.0f);
}

void ScreenAkashNum::appearCountRun() {
    if (getFlagInt(&mTargetCount, sead::SafeString(ksys::gdt::flagname::DungeonClearSealNum()))) {
        mMessageTransceiver.changeState(&sStateAkashNumNumCount);
        return;
    }

    if (updateDurationTimerAndCheckEnded(&mTimer)) {
        mIsActive = false;
        close(static_cast<eui::Screen::CloseOption>(-1));
    }
}

void ScreenAkashNum::appearCountLeave() {}

bool ScreenAkashNum::appearCountReceiveMessage(const ksys::Message& message) {
    return false;
}

}  // namespace uking::ui
