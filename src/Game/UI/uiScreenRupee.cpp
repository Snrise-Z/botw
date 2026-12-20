#include "Game/UI/uiScreenRupee.h"

#include <prim/seadSafeString.h>

#include "Game/Event/eventDemoCall.h"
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

static const sead::SafeString sLayoutName("Rupee_00");

ksys::frm::State<ScreenRupee> sStateRupeeInit("ksys::ui::ScreenBaseEx::StateID_Init",
                                              &ScreenRupee::initEnter, &ScreenRupee::initRun,
                                              &ScreenRupee::initLeave,
                                              &ScreenRupee::initReceiveMessage);
ksys::frm::State<ScreenRupee> sStateRupeeWait("::StateID_Wait", &ScreenRupee::waitEnter,
                                              &ScreenRupee::waitRun, &ScreenRupee::waitLeave,
                                              &ScreenRupee::waitReceiveMessage);
ksys::frm::State<ScreenRupee> sStateRupeeAddRupee("::StateID_AddRupee", &ScreenRupee::addRupeeEnter,
                                                  &ScreenRupee::addRupeeRun,
                                                  &ScreenRupee::addRupeeLeave,
                                                  &ScreenRupee::addRupeeReceiveMessage);
ksys::frm::State<ScreenRupee> sStateRupeeAppearCount("::StateID_AppearCount",
                                                     &ScreenRupee::appearCountEnter,
                                                     &ScreenRupee::appearCountRun,
                                                     &ScreenRupee::appearCountLeave,
                                                     &ScreenRupee::appearCountReceiveMessage);
ksys::frm::State<ScreenRupee> sStateRupeeTempHidden("::StateID_TempHidden",
                                                    &ScreenRupee::tempHiddenEnter,
                                                    &ScreenRupee::tempHiddenRun,
                                                    &ScreenRupee::tempHiddenLeave,
                                                    &ScreenRupee::tempHiddenReceiveMessage);

ScreenRupee::ScreenRupee() : mSoundLinkEvents(this) {}

ScreenRupee::~ScreenRupee() {}

// NON_MATCHING: codegen only; the static layout name sits at a different offset inside the
// translation unit's static data, so its address is materialised differently; the string that
// is returned is the same.
const char* ScreenRupee::getLayoutName_() const {
    return sLayoutName.cstr();
}

// NON_MATCHING: codegen only; the address of the ghost part is materialised after the parts
// layout lookup instead of before it, the parts layout and ghost part values are assigned the
// other way round and the zero event-pair index is widened differently, but the same calls are
// made.
void ScreenRupee::initializeImpl(sead::Heap* heap) {
    initDurationTimerSeconds(&mTimer, 5.0f);

    mMessageTransceiver.setInitialState(&sStateRupeeInit);

    eui::LayoutEx* parts = findPartsLayout_("Pa_PlusMinus_00");
    nn::ui2d::Pane* pane = mLayout->GetPane()->FindPaneByName("T_Rupee_00", true);
    mGhostPart.init(parts, nn::ui2d::DynamicCast<eui::TextBoxEx*>(pane));

    mGhostPart.setFlashAnimator(mLayout->tryCreateAnimatorAuto("Flash", false));

    mSoundLinkEvents.setTexts(0, sead::SafeString("mc_CountUpRupee"),
                              sead::SafeString("mc_CountUpRupeeEnd"));
    mSoundLinkEvents.setTexts(1, sead::SafeString("mc_CountDownRupee"),
                              sead::SafeString("mc_CountDownRupeeEnd"));
}

void ScreenRupee::requestCountScreenMode(s32 mode) {
    mCriticalSection.lock();

    if (mode == 0) {
        if (mMode != 0) {
            if (mMode == 4) {
                open(static_cast<eui::Screen::OpenOption>(1));
            } else {
                mMessageTransceiver.setInitialState(&sStateRupeeInit);
                open(static_cast<eui::Screen::OpenOption>(2));
            }

            mMode = 0;
            mCurrentCount = ksys::gdt::getFlag_CurrentTotalGetRupeeInMiniGame(false);
        }
    } else if (mMode != 0) {
        if (mMode == 4)
            mCurrentCount = ksys::gdt::getFlag_CurrentRupee(false);

        if (mMode >= mode) {
            if (mMessageTransceiver.getState()->getId() ==
                static_cast<ksys::frm::StateBase*>(&sStateRupeeAppearCount)->getId()) {
                if (mMode == 2) {
                    mMessageTransceiver.changeState(&sStateRupeeWait);
                } else if (mMode == 3) {
                    if (mode != 3)
                        mMessageTransceiver.changeState(&sStateRupeeWait);
                    else
                        initDurationTimerSeconds(&mTimer, 5.0f);
                }
            }
            mMode = mode;
        }

        if (!isOpened())
            open(static_cast<eui::Screen::OpenOption>(1));
        else
            changeCountScreenState(mMode);
    }

    mCriticalSection.unlock();
}

void ScreenRupee::changeCountScreenState(s32 mode) {
    mCriticalSection.lock();

    if (mode == 3) {
        if (mMode == 0)
            mTargetCount = ksys::gdt::getFlag_CurrentTotalGetRupeeInMiniGame(false);
        else
            mTargetCount = ksys::gdt::getFlag_CurrentRupee(false);

        mMessageTransceiver.changeState(&sStateRupeeAddRupee);
    } else {
        auto* state = mMessageTransceiver.getState();
        if (state->getId() != static_cast<ksys::frm::StateBase*>(&sStateRupeeWait)->getId() &&
            state->getId() != static_cast<ksys::frm::StateBase*>(&sStateRupeeAddRupee)->getId())
            mMessageTransceiver.changeState(&sStateRupeeWait);
    }

    mCriticalSection.unlock();
}

bool ScreenRupee::requestDisappear(bool immediate) {
    if (immediate) {
        if (mMode != 0)
            return false;

        close(static_cast<eui::Screen::CloseOption>(-1));
        return true;
    }

    if (mMode == 0)
        return false;

    if (mMode != 1 && mMode != 2)
        return false;

    if (mIsActive || mMessageTransceiver.getState()->getId() ==
                         static_cast<ksys::frm::StateBase*>(&sStateRupeeAddRupee)->getId()) {
        mMode = 3;
        return false;
    }

    if (mMode == 1) {
        close(static_cast<eui::Screen::CloseOption>(-1));
        return true;
    }

    mMessageTransceiver.changeState(&sStateRupeeAppearCount);
    mMode = 3;
    return true;
}

bool ScreenRupee::isAddingRupee() {
    if (mIsActive)
        return true;

    return mMessageTransceiver.getState()->getId() ==
           static_cast<ksys::frm::StateBase*>(&sStateRupeeAddRupee)->getId();
}

void ScreenRupee::syncCountAndClose() {
    if (mOpenState == 0 || mOpenState == 3)
        return;

    if (mMode != 0)
        getFlagInt(&mTargetCount, sead::SafeString(ksys::gdt::flagname::CurrentRupee()));
    else
        getFlagInt(&mTargetCount,
                   sead::SafeString(ksys::gdt::flagname::CurrentTotalGetRupeeInMiniGame()));

    mCurrentCount = mTargetCount;
    setCounterNumberStringWithRoll(mLayout, "T_Rupee_00", mCurrentCount, 0, 0);
    close(static_cast<eui::Screen::CloseOption>(-1));
}

void ScreenRupee::requestCountMode() {
    mIsActive = true;

    if (mOpenState == 0 || mOpenState == 3)
        requestCountScreenMode(1);
}

void ScreenRupee::onUpdate() {
    if (isOtherCounterScreenOpenMaybe(mScreenId) && isOpened()) {
        if (mMessageTransceiver.getState()->getId() !=
            static_cast<ksys::frm::StateBase*>(&sStateRupeeTempHidden)->getId()) {
            mMessageTransceiver.changeState(&sStateRupeeTempHidden);
            return;
        }
    }

    mMessageTransceiver.run();
}

void ScreenRupee::onOpenStart() {
    setCounterNumberStringWithRoll(mLayout, "T_Rupee_00", mCurrentCount, 0, 0);
    mGhostPart.resetGhost();
}

void ScreenRupee::onOpenEnd() {
    if (mMessageTransceiver.getState()->getId() ==
        static_cast<ksys::frm::StateBase*>(&sStateRupeeAppearCount)->getId())
        return;

    changeCountScreenState(mMode);
}

void ScreenRupee::onCloseStart() {
    mMessageTransceiver.changeState(&sStateRupeeInit);
}

void ScreenRupee::initEnter() {
    mMode = 4;
    mCurrentCount = 0;
}

void ScreenRupee::initRun() {}

void ScreenRupee::initLeave() {}

bool ScreenRupee::initReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenRupee::waitEnter() {}

void ScreenRupee::waitRun() {
    const s32 count = mMode != 0 ? ksys::gdt::getFlag_CurrentRupee(false) :
                                   ksys::gdt::getFlag_CurrentTotalGetRupeeInMiniGame(false);
    mTargetCount = count;

    if (mCurrentCount != count)
        mMessageTransceiver.changeState(&sStateRupeeAddRupee);
}

void ScreenRupee::waitLeave() {
    mIsActive = false;
}

bool ScreenRupee::waitReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenRupee::addRupeeEnter() {
    mGhostPart.setCountDiff(mTargetCount - mCurrentCount);
}

// NON_MATCHING: codegen only; the address of the temporary string's vtable is reused from the
// earlier temporary instead of being materialised again, which keeps one more value live across
// the calls, and the zero event index is widened differently; the same calls, values and
// conditions are used.
void ScreenRupee::addRupeeRun() {
    const s32 prev_target = mTargetCount;
    if (getFlagInt(&mTargetCount,
                   sead::SafeString(mMode != 0 ?
                                        ksys::gdt::flagname::CurrentRupee() :
                                        ksys::gdt::flagname::CurrentTotalGetRupeeInMiniGame())))
        mGhostPart.setCountDiff(mTargetCount - prev_target);

    if (uking::event::isActiveEventDemo000Or001Or002())
        return;

    if (!isMessageGetClosed())
        return;

    if (mAnimFlags & AnimFlag_OpenEnded)
        return;

    mGhostPart.update();
    mIsActive = false;

    const s32 step = getNumberCountUpStep(mCurrentCount, mTargetCount);
    const s32 count = mCurrentCount + step;
    mCurrentCount = count;
    const s32 target = mTargetCount;
    setCounterNumberStringWithRoll(mLayout, "T_Rupee_00", count, target, step);

    if (count == target) {
        mSoundLinkEvents.invokeEndEventAndClear();

        if (mMode == 3)
            mMessageTransceiver.changeState(&sStateRupeeAppearCount);
        else
            mMessageTransceiver.changeState(&sStateRupeeWait);
    } else if (mGhostPart.isPlus()) {
        mSoundLinkEvents.invokeStartEvent(0);
    } else {
        mSoundLinkEvents.invokeStartEvent(1);
    }
}

void ScreenRupee::addRupeeLeave() {}

bool ScreenRupee::addRupeeReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenRupee::appearCountEnter() {
    if (mMode == 3)
        initDurationTimerSeconds(&mTimer, 5.0f);
    else
        initDurationTimerSeconds(&mTimer, 2.0f);
}

// NON_MATCHING: codegen only; the address of the target count is materialised before the mode is
// loaded instead of after it, but the same calls and comparisons are made.
void ScreenRupee::appearCountRun() {
    if (getFlagInt(&mTargetCount,
                   sead::SafeString(mMode != 0 ?
                                        ksys::gdt::flagname::CurrentRupee() :
                                        ksys::gdt::flagname::CurrentTotalGetRupeeInMiniGame()))) {
        mMessageTransceiver.changeState(&sStateRupeeAddRupee);
        return;
    }

    if (updateDurationTimerAndCheckEnded(&mTimer))
        close(static_cast<eui::Screen::CloseOption>(-1));
}

void ScreenRupee::appearCountLeave() {}

bool ScreenRupee::appearCountReceiveMessage(const ksys::Message& message) {
    return false;
}

void ScreenRupee::tempHiddenEnter() {
    mLayout->startAnimCloseImpl_(false, false);
}

void ScreenRupee::tempHiddenRun() {
    if (!mLayout->isAnimCloseEnd(false))
        return;

    if (isOtherCounterScreenOpenMaybe(mScreenId)) {
        mIsInitialized = false;
        return;
    }

    mIsInitialized = true;

    const s32 prev_mode = mMode;
    mMode = 1;
    requestCountScreenMode(prev_mode);
}

void ScreenRupee::tempHiddenLeave() {
    mIsInitialized = true;
}

bool ScreenRupee::tempHiddenReceiveMessage(const ksys::Message& message) {
    return false;
}

}  // namespace uking::ui
