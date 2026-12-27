#include "Game/UI/uiScreenMamoNum.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlagNames.h"

bool getFlagInt(s32* value, const sead::SafeString& name);

namespace uking::ui {

extern ksys::frm::State<ScreenMamoNum> sStateMamoNumInit;
extern ksys::frm::State<ScreenMamoNum> sStateMamoNumWait;
extern ksys::frm::State<ScreenMamoNum> sStateMamoNumNumCount;

inline void ScreenMamoNum::selectOpenState(s32 mode) {
    if (mode == Mode_Timed) {
        mTargetCount = ksys::gdt::getFlag_CurrentMamo();
        mMessageTransceiver.changeState(&sStateMamoNumNumCount);
        return;
    }

    const auto* state = mMessageTransceiver.getState();
    if (state->getId() != static_cast<ksys::frm::StateBase*>(&sStateMamoNumWait)->getId() &&
        state->getId() != static_cast<ksys::frm::StateBase*>(&sStateMamoNumNumCount)->getId())
        mMessageTransceiver.changeState(&sStateMamoNumWait);
}

void ScreenMamoNum::openMamoCounter(s32 mode) {
    if (mCurrentCount == 0)
        mCurrentCount = ksys::gdt::getFlag_CurrentMamo();

    mMode = mode;
    if (isOpened())
        selectOpenState(mode);
    else
        open(static_cast<OpenOption>(1));
}

bool ScreenMamoNum::closeOrDefer() {
    if (mMode != Mode_Normal)
        return false;

    if (mMessageTransceiver.getState()->getId() ==
        static_cast<ksys::frm::StateBase*>(&sStateMamoNumNumCount)->getId()) {
        mMode = Mode_Timed;
        return false;
    }

    close(static_cast<CloseOption>(-1));
    return true;
}

void ScreenMamoNum::onOpenStart() {
    setCounterNumberStringWithRoll(mLayout, "T_Num_00", mCurrentCount, 0, 0);
    mGhostPart.resetGhost();
}

void ScreenMamoNum::onOpenEnd() {
    selectOpenState(mMode);
}

void ScreenMamoNum::onCloseStart() {
    mMessageTransceiver.changeState(&sStateMamoNumInit);
}

void ScreenMamoNum::waitRun() {
    mTargetCount = ksys::gdt::getFlag_CurrentMamo();
    if (mCurrentCount != mTargetCount)
        mMessageTransceiver.changeState(&sStateMamoNumNumCount);
}

void ScreenMamoNum::numCountEnter() {
    mGhostPart.setCountDiff(s32(u32(mTargetCount) - u32(mCurrentCount)));
}

void ScreenMamoNum::appearCountEnter() {
    initDurationTimerSeconds(&mTimer, 5.0f);
}

void ScreenMamoNum::appearCountRun() {
    if (getFlagInt(&mTargetCount, sead::SafeString(ksys::gdt::flagname::CurrentMamo()))) {
        mMessageTransceiver.changeState(&sStateMamoNumNumCount);
        return;
    }

    if (updateDurationTimerAndCheckEnded(&mTimer))
        close(static_cast<CloseOption>(-1));
}

}  // namespace uking::ui
