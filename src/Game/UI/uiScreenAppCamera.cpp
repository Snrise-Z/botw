#include "Game/UI/uiScreenAppCamera.h"

#include <container/seadPtrArray.h>
#include <math/seadBoundBox.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2AssetExecutorSLink.h>
#include <xlink2/xlink2Event.h>
#include <xlink2/xlink2EventSLink.h>
#include <xlink2/xlink2UserInstance.h>
#include <xlink2/xlink2UserInstanceSLink.h>
#include <xlink2/xlink2Util.h>

#include "Game/Actor/Player/actPlayerBase.h"
#include "Game/Actor/Player/actPlayerInfo.h"
#include "Game/Framework/frmCaptureGate.h"
#include "Game/PauseCtrl.h"
#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiManager.h"
#include "Game/UI/uiScreenAppMap.h"
#include "Game/UI/uiScreenAppMapDungeon.h"
#include "Game/UI/uiSystemWindow_02PAScreen.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "KingSystem/System/UI/euiScreenMgr.h"
#include "KingSystem/System/UI/euiSoundLink2User.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/euiUIController.h"
#include "KingSystem/System/UI/ui2dTextBox.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Thread/MessageDispatcher.h"
#include "nn/font/nnFontUtil.h"

namespace uking::ui {

namespace {

/// Zoom acceleration per frame for the two stick directions.
const f32 cZoomAcceleration[2] = {0.01f, -0.01f};

/// Fades out (or kills, when @a fade is negative) the SLink event held by @a handle, mirroring
/// xlink2::HandleSLink::fade.
void fadeHandle(xlink2::HandleSLink* handle, s32 fade) {
    xlink2::Event* event = handle->getEvent();
    if (event == nullptr || event->getCreateId() != static_cast<u32>(handle->getCreateId()))
        return;

    xlink2::UserInstance* user = event->getUserInstance();
    user->checkAndErrorCallInCalc(
        "HandleSLink::fade(%s)", xlink2::solveOffset<char>(event->getAssetCallTable()->keyNamePos));
    user->printLogFadeOrKill(
        handle->getEvent(), "HandleSLink::fade(%s)",
        xlink2::solveOffset<char>(handle->getEvent()->getAssetCallTable()->keyNamePos));
    handle->getEvent()->fade(fade);
}

}  // namespace

ksys::frm::State<ScreenAppCamera> sStateCameraWait("::StateID_Wait", &ScreenAppCamera::waitEnter,
                                                   &ScreenAppCamera::waitRun,
                                                   &ScreenAppCamera::waitLeave,
                                                   &ScreenAppCamera::waitReceiveMessage);

ksys::frm::State<ScreenAppCamera> sStateCameraShooting("::StateID_Shooting",
                                                       &ScreenAppCamera::shootingEnter,
                                                       &ScreenAppCamera::shootingRun,
                                                       &ScreenAppCamera::shootingLeave,
                                                       &ScreenAppCamera::shootingReceiveMessage);

ksys::frm::State<ScreenAppCamera>
    sStateCameraCheckPicture("::StateID_CheckPicture", &ScreenAppCamera::checkPictureEnter,
                             &ScreenAppCamera::checkPictureRun, &ScreenAppCamera::checkPictureLeave,
                             &ScreenAppCamera::checkPictureReceiveMessage);

void ScreenAppCamera::invoked1() {
    if (mPhotoDataSize == 0)
        return;

    const bool is_picture_book = mFocusRegistered && mFocusPictureBookPhoto;
    const sead::SafeString& name = is_picture_book ?
                                       static_cast<const sead::SafeString&>(mPhotoName) :
                                       sead::SafeString::cEmptyString;

    SaveSystem::instance()->saveAlbumPicture(mPhotoData, name, mPhotoDataSize);

    if (is_picture_book) {
        mFocusLayout->startAnimCloseImpl_(false, true);
        mPrevAlbumPictureNotFound = false;
        mAlbumPictureNotFound = false;
        mRequestAlbumRegistration = true;
    }

    countObtainedMemoryPhotos(mPhotoNum++);
}

void ScreenAppCamera::invoked2() {
    if (mPictureBookPhotoDataSize == 0)
        return;

    SaveSystem::instance()->registerPictureBookPhoto(
        mPictureBookPhotoData, static_cast<const sead::SafeString&>(mPhotoName),
        mPictureBookPhotoDataSize);
    selectPictureBookEntryByName(static_cast<const sead::SafeString&>(mPhotoName));
}

void ScreenAppCamera::waitLeave() {}

void ScreenAppCamera::shootingLeave() {}

// NON_MATCHING: codegen only; the compiler shares one load of the photo buffer between the two
// arguments of encodeTextureToJpeg where the original loads it once per argument, and it schedules
// the stores that initialise the picture info slightly differently.
void ScreenAppCamera::checkPictureEnter() {
    // The pictures are only encoded when the layout was built for the default viewer.
    if (getViewerType() == 0) {
        if (mPhotoData != nullptr)
            memset(mPhotoData, 0, 0x1e000);
        mPhotoDataSize = encodeTextureToJpeg(mPhotoData, mPhotoData, mCaptureTextureData, 0x10000);

        if (mCapturePictureBookPhoto) {
            if (mPictureBookPhotoData != nullptr)
                memset(mPictureBookPhotoData, 0, 0x1e000);
            mPictureBookPhotoDataSize = encodeTextureToJpeg(
                mPictureBookPhotoData, mPictureBookPhotoData, mPictureBookTextureData, 0x5000);
        }
    }

    if (mUIoffAnim != nullptr)
        mUIoffAnim->StopAtMax();

    requestCapture_();

    SystemWindow_02PAScreen::PictureInfo info;
    info.mAlbumTextureData = &mCaptureTextureData;
    info.mPictureBookTextureData = &mPictureBookTextureData;
    info.mTargetName = mPhotoName;
    info.mIsNew = mCapturePictureBookPhoto;
    mCapturePart->openWithPicture(info);

    mCapturePart->mAlbumSaveDelegate = &mAlbumSaveDelegate;
    mCapturePart->mPictureBookRegisterDelegate = &mPictureBookRegisterDelegate;

    mControlGuidePart.clearEntries(true);

    mShotOutAnim->PlayAuto(1.0f);
}

void ScreenAppCamera::checkPictureRun() {
    if (mCapturePart != nullptr && mCapturePart->getState() != 0)
        return;

    mMessageTransceiver.changeState(&sStateCameraWait);
}

void ScreenAppCamera::checkPictureLeave() {
    if (mUIoffAnim != nullptr)
        mUIoffAnim->StopAtMin();

    setControlGuideForMode(mSelfyMode, true);

    if (mPhotoData != nullptr)
        delete[] mPhotoData;
    if (mPictureBookPhotoData != nullptr)
        delete[] mPictureBookPhotoData;

    mPhotoData = nullptr;
    mPictureBookPhotoData = nullptr;

    if (mCaptureMemAddr.isValid()) {
        mCaptureMemAddr.deleteGPUMemBlock();
        mCaptureMemAddr.invalidate();
    }
}

// NON_MATCHING: codegen only; the temporary message type that each of the two send calls passes is
// placed at a different stack offset than in the original.
void ScreenAppCamera::onUpdate() {
    Manager::instance()->saveScopeGuideValueMaybe(mScanningLineLayout->mAnimatorLoop);

    if (mOpenState == 1 || mOpenState == 2)
        mControlGuidePart.applyPendingEntries();

    // Bit 5 of the map app state flags hides the sensor target while the map app is busy.
    if (!isUiMenuModeActive() && (Manager::instance()->mMapAppStateFlags & 0x20) == 0)
        updateSensorTargetInfo();

    mMessageTransceiver.run();

    if (ksys::MessageDispatcher::instance()->isProcessingOnCurrentThread())
        mMsgTransceiver.sendMessageOnProcessingThread(mCameraActorTransceiverId, 0x08800001,
                                                      &mCameraZoom, false);
    else
        mMsgTransceiver.sendMessage(mCameraActorTransceiverId, 0x08800001, &mCameraZoom, false);

    if (!isOpening())
        mOpenStarted = false;
}

const char* ScreenAppCamera::getLayoutName_() const {
    return "AppCamera_00";
}

void ScreenAppCamera::shootingEnter() {
    fadeHandle(&mZoomSoundHandle, -1);

    mShotInAnim->PlayAuto(1.0f);

    Manager::instance()->requestCameraMenuOpen();

    mCaptureGateWasEnabled = frm::CaptureGate::instance()->setEnabled(false);
    mShotInProgress = true;
}

// NON_MATCHING: codegen only; the compiler keeps the address of mShotInAnim in a callee-saved
// register across the branch instead of re-forming it at each use.
void ScreenAppCamera::shootingRun() {
    if (mShotInProgress) {
        if (mCaptureGateWasEnabled) {
            mShotInAnim->PlayFromCurrent(eui::Animator::Once, 1.0f);
            calledFromM159();
            mShotInProgress = false;
        } else {
            mCaptureGateWasEnabled = frm::CaptureGate::instance()->setEnabled(false);
            if (mCaptureGateWasEnabled) {
                mShotInAnim->PlayFromCurrent(eui::Animator::Once, 1.0f);
                calledFromM159();
                mShotInProgress = false;
            } else {
                mShotInAnim->StopAtMin();
            }
        }
    }

    if (mShotInAnim->mRate == 0.0f)
        ++mShotEndFrames;

    if (mShotEndFrames == 3) {
        mBoxCursorNode = nullptr;
        mMessageTransceiver.changeState(&sStateCameraCheckPicture);
    }
}

// NON_MATCHING: codegen only; the same calls and branches are emitted, but the register
// allocation, the order in which the independent conditions are evaluated and the stack frame
// differ.
void ScreenAppCamera::waitRun() {
    Manager* manager = Manager::instance();

    if (manager->mMenuType - 1 < 4)
        return;
    if (manager->mStateFlags & 0x18)
        return;
    if (manager->mMenuState == 1)
        return;

    updateTargetDetectFrame();
    updateZoom();

    const u32 trig_mask = ksys::gdt::getFlag_JumpButtonChange(false) ? 0x2 : 0x8;

    if ((mFlags & 0x40) && getActiveControlIfAny(this) != nullptr && mUIController != nullptr &&
        mUIController->isTrig(trig_mask)) {
        if (mSelfyMode) {
            mSelfyMode = false;
            setControlGuideForMode(0, true);
            invokeSoundLink2Event_("mc_ChangeNormal");
        } else {
            mSelfyMode = true;
            setControlGuideForMode(1, true);
            invokeSoundLink2Event_("mc_ChangeSelfy");
        }
    }

    auto* screen_mgr = eui::ScreenMgr::instance();

    bool is_screen_open;
    eui::Screen* screen = screen_mgr->getScreen(0x2b);
    if (screen != nullptr && !screen->isClosed()) {
        is_screen_open = true;
    } else {
        eui::Screen* other = screen_mgr->getScreen(0x3e);
        is_screen_open = other != nullptr && !other->isClosed();
    }

    const bool pause_flag = PauseCtrl::instance()->hasAnyFlag();

    eui::Screen* const screen20 = screen_mgr->getScreen(0x20);
    eui::Screen* const screen21 = screen_mgr->getScreen(0x21);

    bool album_missing = false;
    if (eui::Screen* screen = screen_mgr->getScreen(0x2a)) {
        if (sead::IsDerivedFrom<ScreenAppMap>(screen))
            album_missing = !static_cast<ScreenAppMap*>(screen)->isPictureReleased();
    }

    bool dungeon_released = true;
    if (eui::Screen* screen = screen_mgr->getScreen(0x22)) {
        if (sead::IsDerivedFrom<ScreenAppMapDungeon>(screen))
            dungeon_released =
                isAppMapDungeonPictureReleased(static_cast<ScreenAppMapDungeon*>(screen));
    }

    bool can_shoot;
    if (screen20 == nullptr && screen21 == nullptr && !album_missing) {
        can_shoot = dungeon_released && screen_mgr->getScreen(0x39) == nullptr;
    } else {
        can_shoot = false;
    }

    if (static_cast<u32>(mPhotoNum) > 0x2f || is_screen_open) {
        canActivateRune(3, nullptr);
        return;
    }

    const bool is_closing = isClosing();
    if (!canActivateRune(3, nullptr) || !(can_shoot && !pause_flag) || is_closing)
        return;

    act::PlayerBase* player = act::PlayerInfo::instance()->getPlayer();

    bool trigger = false;
    if ((mFlags & 0x40) && getActiveControlIfAny(this) != nullptr && mUIController != nullptr &&
        mUIController->isTrig(1)) {
        trigger = true;
    } else if (player != nullptr && isPlayerActionButtonTrig(player->mController, 0x1f)) {
        trigger = true;
    }

    if (trigger)
        mMessageTransceiver.changeState(&sStateCameraShooting);
}

// NON_MATCHING: codegen only; the compiler reads the pad hold mask as a word and extracts the
// stick direction bit from it instead of loading the byte, and allocates/schedules the remaining
// instructions differently.
void ScreenAppCamera::updateZoom() {
    bool zoom_started = false;
    bool zoom_finished = false;

    if (!(mFlags & 0x40) || getActiveControlIfAny(this) == nullptr || mUIController == nullptr ||
        (mUIController->getHoldMask() & 0x30000) == 0) {
        mZoomVelocity = 0;
    } else {
        const f32 prev_zoom = mCameraZoom;

        f32 acceleration = 0.01f;
        if ((mFlags & 0x40) && getActiveControlIfAny(this) != nullptr && mUIController != nullptr)
            acceleration = cZoomAcceleration[(mUIController->getHoldMask() >> 17) & 1];

        const f32 velocity = sead::Mathf::clamp(acceleration + mZoomVelocity, -0.06f, 0.06f);
        mZoomVelocity = velocity;

        const f32 zoom = sead::Mathf::clamp(velocity + mCameraZoom, 0.0f, 1.0f);
        mCameraZoom = zoom;
        ksys::gdt::setFlag_CameraZoom(zoom, false);
        if (mZoomAnim != nullptr)
            mZoomAnim->Stop(zoom * 100.0f);

        if (prev_zoom != zoom) {
            zoom_started = zoom != 0.0f && zoom != 1.0f;
            zoom_finished = zoom == 0.0f || zoom == 1.0f;
        }
    }

    xlink2::Event* event = mZoomSoundHandle.getEvent();
    const bool handle_valid =
        event != nullptr &&
        event->getCreateId() == static_cast<u32>(mZoomSoundHandle.getCreateId());

    if (zoom_started) {
        if (!handle_valid) {
            xlink2::UserInstanceSLink* sound_user =
                mSoundLink2User ?
                    static_cast<eui::SoundLink2User*>(mSoundLink2User)->getUserInstance() :
                    nullptr;

            if (sound_user != nullptr)
                mZoomSoundHandle = sound_user->searchAndEmit("mc_zoomLoop");
            else
                mZoomSoundHandle.reset();
        }
    } else if (event != nullptr && handle_valid) {
        fadeHandle(&mZoomSoundHandle, -1);
    }

    if (zoom_finished)
        invokeSoundLink2Event_("mc_zoomEnd");
}

}  // namespace uking::ui
