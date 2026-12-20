#include "Game/UI/uiScreenSystemWindow01.h"

#include <cstdlib>
#include "Game/AOC/aocHardModeManager.h"
#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiDurationTimer.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/euiPictureMaterial.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiUIController.h"
#include "KingSystem/System/UIGlue.h"

namespace uking::ui {

namespace {

/// The name of the window's layout.
const sead::SafeString sLayoutName("SystemWindow_01");

/// The message set that the window's button and text messages are looked up in.
const sead::SafeString sMessageSet("LayoutMsg/SystemWindow_01");

/// The buttons that must be held down for "Save and Quit" to save immediately.
constexpr u32 cSaveAndQuitButtonMask = 0x42c10;

}  // namespace

/// The save slot that the caller selected before opening the window.
s32 sSelectedSlotIndex = -1;

/// The file button that the box cursor currently sits on, or -1 when it sits on the save/load
/// button.
s32 sSelectedFileIndex = -1;

/// The number of the save slot the player picked.
s32 sSelectedSlotNumber = -1;

/// The mode the window was opened with.
s32 sMode = 3;

/// Set while the "Save and Quit" sequence is running.
bool sSaveAndQuitActive = false;

/// Set once the "Save and Quit" selection has been confirmed.
bool sSaveAndQuitConfirmed = false;

// NON_MATCHING: codegen only - the running "all released" state and the per-loader results are
// kept in different registers, so the loop body's instruction order differs.
void ScreenSystemWindow01::finishClose() {
    bool all_released = true;
    for (s32 i = 0; i < cNumSaveSlots; ++i) {
        PictureLoader& loader = mPictureLoaders[i];
        if (loader.isLoaded()) {
            loader.requestUnload();
            all_released = false;
        } else {
            all_released = all_released && loader.isReleased();
        }
    }

    if (all_released)
        mFlags |= ScreenBaseEx::Flag_AllPictureLoadersReleased;
}

// NON_MATCHING: codegen only - the two animator-rate blocks are laid out in the opposite order,
// the save-system instance is loaded at a slightly different point, and registers are allocated
// differently.
void ScreenSystemWindow01::onUpdate() {
    mPaneSlideGroup.updatePaneSlideGroup(1.0f);
    for (s32 i = 0; i < cNumSaveSlots; ++i)
        mPictureLoaders[i].update();

    if (mToCheckAnimator->mFrame != 0.0f && sMode != 0 && mPicLoadAnimator != nullptr &&
        mPicLoadAnimator->mFrame == 0.0f) {
        if (sSelectedFileIndex >= 0) {
            const s32 index =
                static_cast<u32>(sSelectedFileIndex) < cNumSaveSlots ? sSelectedFileIndex : 0;
            PictureLoader& loader = mPictureLoaders[index];
            if (loader.isLoaded()) {
                nn::ui2d::TextureInfo* texture = loader.getLoadedResourceData();
                if (texture != nullptr && mMaterial != nullptr)
                    reinterpret_cast<eui::PictureMaterial*>(mMaterial)->mTexMap->mTexture = texture;
                mPicLoadAnimator->PlayAuto(1.0f);
            }
        }
    }

    if (!isOpened())
        return;

    if (mUpdateSaveSlotButtonsPending)
        mUpdateSaveSlotButtonsPending = !updateSaveSlotButtons(this);

    if (mLoadSaveSlotCaptionPicturesPending)
        mLoadSaveSlotCaptionPicturesPending = !loadSaveSlotCaptionPictures();

    if (sSaveAndQuitActive && sSelectedFileIndex >= 0) {
        if (sMode != 0)
            return;

        updateDurationTimer(&mSaveTimer);

        if ((mToSaveAnimator->mFlags & eui::Animator::Flag_Finished) != 0) {
            sSaveAndQuitActive = false;
            close(static_cast<eui::Screen::CloseOption>(-1));
            return;
        }

        auto* save = SaveSystem::instance();
        if (mSaveRequestPending) {
            if (save->isIdle() && save->requestSave())
                mSaveRequestPending = false;
            return;
        }

        if (!isDurationTimerFinished(&mSaveTimer))
            return;
        if (mToSaveAnimator->mRate != 0.0f)
            return;
        if (!save->isFinishedSaving())
            return;

        mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
        mToSaveAnimator->PlayAuto(1.0f);
        return;
    }

    if (mToCheckAnimator->mRate == 0.0f) {
        if ((mToCheckAnimator->mFlags & eui::Animator::Flag_Finished) == 0) {
            if ((mFlags & ScreenBaseEx::Flag_CanCloseByBoxCursor) != 0 &&
                getActiveControlIfAny(this) != nullptr && mUIController != nullptr &&
                mUIController->isBoxCursorActive_()) {
                if (!mSaveLoadSelected &&
                    (mButtonGroup->mFlags & eui::ButtonGroup::Flag_InputEnabled) != 0) {
                    mCancelRequested = true;
                    handleCancelInput();
                    return;
                }
            }

            if (sMode == 1) {
                updateSaveAndQuit();
                return;
            }

            if (sMode == 0) {
                sead::DateTime now;
                now.setNow();
                sead::CalendarTime time;
                now.getCalendarTime(&time);
                sead::FixedSafeString<128> date;
                formatDate(time, date);
                setWidgetString(mRootLayout, "T_Day_00", date);
            }
        } else {
            if (mToCheckAnimator->mFrame == mToCheckAnimator->GetFrameSize()) {
                for (s32 i = 0; i < cNumButtons; ++i)
                    mButtons[i]->SetActive(false);
                mButtons[ButtonIndex_Load]->SetActive(true);
                mButtons[ButtonIndex_Save]->SetActive(true);

                if (mCancelRequested) {
                    inactivateBoxCursor_();
                    mButtons[ButtonIndex_Load]->DownOff(false);
                    return;
                }

                mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
            } else {
                mUpdateSaveSlotButtonsPending = !updateSaveSlotButtons(this);
                mButtons[ButtonIndex_Load]->SetActive(false);
                mButtons[ButtonIndex_Save]->SetActive(false);
                setPrimaryBoxCursorNode_(
                    findBoxCursorNodeByTag_(sSelectedFileIndex + cFileButtonTagFirst));
                mBoxCursorNode = nullptr;
                mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
            }
        }
    } else {
        if ((mFlags & ScreenBaseEx::Flag_CanCloseByBoxCursor) != 0)
            getActiveControlIfAny(this);

        if ((mFlags & ScreenBaseEx::Flag_CanCloseByBoxCursor) != 0 &&
            getActiveControlIfAny(this) != nullptr && mUIController != nullptr &&
            mUIController->isBoxCursorActive_())
            mCancelRequested = true;
    }
}

void ScreenSystemWindow01::updateSaveAndQuit() {
    if (sSelectedSlotIndex < 0) {
        mSaveDelayStarted = false;
        return;
    }

    auto* save = SaveSystem::instance();
    if (save == nullptr)
        return;
    if (!save->isIdle())
        return;
    if (save->isSaveBlocked(false))
        return;

    if (mSaveInProgress) {
        updateDurationTimer(&mSaveTimer);
        if (!save->isFinishedSaving())
            return;
        if (!isDurationTimerFinished(&mSaveTimer))
            return;
        quick_exit(0);
    }

    SaveSystem::SaveSlotInfo* info = save->getSlotInfoByRecency(sSelectedSlotIndex, false);
    if (!info->mIsValid || info->mIsAutoSave ||
        (mFlags & ScreenBaseEx::Flag_CanCloseByBoxCursor) == 0 ||
        getActiveControlIfAny(this) == nullptr || mUIController == nullptr ||
        mUIController->getHoldMask() != cSaveAndQuitButtonMask) {
        mSaveDelayStarted = false;
        return;
    }

    if (!mSaveDelayStarted) {
        initDurationTimerSeconds(&mSaveAndQuitTimer, 3.0f);
        mSaveDelayStarted = true;
    }

    updateDurationTimer(&mSaveAndQuitTimer);
    if (!checkDurationTimerEnded(&mSaveAndQuitTimer))
        return;

    save->requestSaveToSlot(info->mSlotNumber);
    mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
    mSaveInProgress = true;
    initDurationTimerSeconds(&mSaveTimer, 2.0f);
    ksys::ui::showLoadSaveIcon(true);
}

void ScreenSystemWindow01::onOpenStart() {
    sSelectedSlotIndex = -1;
    sSelectedFileIndex = -1;
    sSaveAndQuitActive = false;
    sSaveAndQuitConfirmed = false;
    mSaveDelayStarted = false;
    mSaveInProgress = false;
    initDurationTimerSeconds(&mSaveAndQuitTimer, 0.0f);
    requestCapture_();

    if (sMode != 0)
        mLoadSaveSlotCaptionPicturesPending = !loadSaveSlotCaptionPictures();
}

void ScreenSystemWindow01::onOpenEnd() {
    mButtonGroup->mFlags |= eui::ButtonGroup::Flag_InputEnabled;

    if (sMode != 0) {
        mButtons[ButtonIndex_Load]->SetActive(false);
        mButtons[ButtonIndex_Save]->SetActive(false);
        setPrimaryBoxCursorNode_(findBoxCursorNodeByTag_(cFileButtonTagFirst));
    } else {
        mButtons[ButtonIndex_Load]->SetActive(true);
        mButtons[ButtonIndex_Save]->SetActive(true);
        setPrimaryBoxCursorNode_(findBoxCursorNodeByTag_(0x60));
    }

    mBoxCursorNode = nullptr;
}

void ScreenSystemWindow01::onCloseStart() {
    if (!mCancelRequested)
        return;

    if (sMode == 1 || sMode == 2)
        invokeSoundLink2Event_("mc_CloseOnlyLoad");
}

void ScreenSystemWindow01::onCloseEnd() {}

void ScreenSystemWindow01::onButtonOnStart(eui::AnimButton* button) {
    const s32 tag = button->mTag;
    if ((tag & ~1) == 0x60) {
        sSelectedSlotIndex = -1;
        return;
    }

    sSelectedFileIndex = tag - cFileButtonTagFirst;
    const s32 index =
        static_cast<u32>(tag - cFileButtonTagFirst) < cNumSaveSlots ? tag - cFileButtonTagFirst : 0;
    mPaneSlideItems[index].clampSlideTarget(false);
}

// NON_MATCHING: codegen only - the two tag comparisons are emitted in the opposite order,
// registers and stack slots are allocated differently, and one message string temporary is
// materialised in a different place.
void ScreenSystemWindow01::onButtonDownStart(eui::AnimButton* button) {
    const s32 tag = button->mTag;

    if (tag == 0x61) {
        invokeSoundLink2Event_("mc_saveload");
        mButtons[ButtonIndex_Load]->SetActive(false);
        mButtons[ButtonIndex_Save]->SetActive(false);
        mSaveLoadSelected = true;
        mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;

        if (sMode == 2)
            invokeSoundLink2Event_("mc_GameStart");
        return;
    }

    if (tag == 0x60) {
        mButtons[ButtonIndex_Load]->SetActive(false);
        mButtons[ButtonIndex_Save]->SetActive(false);
        mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
        return;
    }

    mCancelRequested = false;
    mButtonGroup->ForceOffAll();
    setPrimaryBoxCursorNode_(findBoxCursorNodeByTag_(sMode == 2 ? 0x61 : 0x60));
    mBoxCursorNode = nullptr;
    sSelectedFileIndex = tag - cFileButtonTagFirst;

    eui::MessageString text;
    eui::MessageString button_msg;
    sead::FixedSafeString<16> id;

    if (sMode == 2) {
        id.format("%04d", 6);
        if (getMessage(sMessageSet, id, text) == 0)
            setWidgetString_0(mRootLayout, "T_Text_00", text);

        id.format("%04d", 7);
        if (getMessage(sMessageSet, id, button_msg) == 0)
            setWidgetString_0(mButtonRLayout, "T_Btn_00", button_msg);
    } else {
        id.format("%04d", 5);
        if (getMessage(sMessageSet, id, text) == 0)
            setWidgetString_0(mRootLayout, "T_Text_00", text);

        id.format("%04d", 3);
        if (getMessage(sMessageSet, id, button_msg) == 0)
            setWidgetString_0(mButtonRLayout, "T_Btn_00", button_msg);
    }

    setSaveSlotInfoPanes(sSelectedFileIndex);
    mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
    mToCheckAnimator->PlayAuto(1.0f);
}

// NON_MATCHING: codegen only - the empty-string test picks the safe string with a conditional
// select instead of a branch, and the widget-name strings are built in different registers.
void ScreenSystemWindow01::setSaveSlotInfoPanes(s32 index) {
    auto* save = SaveSystem::instance();
    SaveSystem::SaveSlotInfo* info = save->getSlotInfoByRecency(index, false);

    sead::CalendarTime time;
    if (info->mIsValid)
        info->mDateTime.getCalendarTime(&time);
    else {
        sead::DateTime now;
        now.setNow();
        now.getCalendarTime(&time);
    }

    sead::FixedSafeString<128> date;
    formatDate(time, date);
    if (isRIDDemoAnd28IsOne())
        date.clear();
    setWidgetString(mRootLayout, "T_Day_00", date);

    const sead::SafeString& name = info->mStr0c0.isEmpty() ? info->mStr1d8 : info->mStr0c0;
    eui::MessageString place;
    getLocationMarker(name, place);
    setWidgetString_0(mRootLayout, "T_Place_00", place);

    if (mPicLoadAnimator != nullptr)
        mPicLoadAnimator->StopAtMin();

    mAutoSaveAnimator->Stop(info->mIsAutoSave ? 1.0f : 0.0f);
    mClearAnimator->Stop(info->mIsGameClear ? 1.0f : 0.0f);
}

// NON_MATCHING: codegen only - the mode test is emitted as an inverted fall-through using a
// different boundary value instead of the direct compare-and-branch of the original.
void ScreenSystemWindow01::onButtonDownEnd(eui::AnimButton* button) {
    const s32 tag = button->mTag;

    if (tag == 0x60) {
        if (sMode != 1 && sMode != 2) {
            close(static_cast<eui::Screen::CloseOption>(-1));
            return;
        }

        mToCheckAnimator->PlayAuto(-1.0f);
        mButtonGroup->mFlags &= ~eui::ButtonGroup::Flag_InputEnabled;
        return;
    }

    if (tag != 0x61)
        return;

    auto* save = SaveSystem::instance();
    if (save == nullptr)
        return;

    if (sMode == 0) {
        sSaveAndQuitActive = true;
        mToSavingAnimator->PlayAuto(1.0f);
        initDurationTimerSeconds(&mSaveTimer, 1.0f);
        sSelectedFileIndex = 0;
        mSaveRequestPending = false;

        if (save->isIdle() && save->requestSave())
            return;

        mSaveRequestPending = true;
        return;
    }

    if (!save->isIdle_0())
        return;

    SaveSystem::SaveSlotInfo* info = save->getSlotInfoByRecency(sSelectedFileIndex, false);
    if (info->mIsValid) {
        sSelectedSlotNumber = info->mSlotNumber;

        if (auto* hard_mode_mgr = aoc::HardModeManager::instance()) {
            hard_mode_mgr->setFlag(aoc::HardModeManager::Flag::EnableHardMode, info->mIsHardMode);
        }
    }

    sSaveAndQuitActive = true;
    sSaveAndQuitConfirmed = true;
}

// NON_MATCHING: codegen only - the empty-string test picks the safe string with a conditional
// select instead of a branch, and the widget-name strings are built in different registers.
void ScreenSystemWindow01::setSaveSlotButtonInfoPanes(s32 index) {
    auto* save = SaveSystem::instance();
    SaveSystem::SaveSlotInfo* info = save->getSlotInfoByRecency(index, false);

    sead::CalendarTime time;
    info->mDateTime.getCalendarTime(&time);

    sead::FixedSafeString<128> date;
    formatDate(time, date);
    if (isRIDDemoAnd28IsOne())
        date.clear();
    setWidgetString(mFileLayouts[index], "T_Day_00", date);

    const sead::SafeString& name = info->mStr0c0.isEmpty() ? info->mStr1d8 : info->mStr0c0;
    eui::MessageString place;
    getLocationMarker(name, place);
    setWidgetString_0(mFileLayouts[index], "T_Place_00", place);

    const s32 slot = index < cNumSaveSlots ? index : 0;
    mAutoSaveAnimators[slot]->Stop(info->mIsAutoSave ? 1.0f : 0.0f);
    mClearAnimators[slot]->Stop(info->mIsGameClear ? 1.0f : 0.0f);
}

}  // namespace uking::ui
