#include "Game/UI/uiSystemWindow_02PAScreen.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiPickUpWinMaterial.h"
#include "Game/UI/uiScreenAppCamera.h"
#include "Game/UI/uiScreenEx.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/Framework/frmState.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/Graphics/aglTextureDataAccessor.h"
#include "KingSystem/System/UI/euiAnimButton.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiDynamicCapturePane.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiMessageString.h"
#include "KingSystem/System/UI/uiControl.h"

namespace uking::ui {

namespace {

/// Name of the picture loader requester used for the picture book pictures.
const sead::SafeString sRequester("SystemWindow_02PAScreen");

/// Message set of the camera app's layout.
const sead::SafeString sMessageSet("LayoutMsg/AppCamera_00");

/// Copies @a src into @a dst. This is what agl::TextureData's copy assignment operator does; it
/// cannot be used directly because the union that aliases the texture's byte size prevents the
/// compiler from generating it for our agl model.
void copyTextureData(agl::TextureData& dst, const agl::TextureData& src) {
    auto* d = static_cast<agl::TextureDataAccessor*>(&dst);
    const auto* s = static_cast<const agl::TextureDataAccessor*>(&src);
    d->mImageAddr = s->mImageAddr;
    d->mMipAddr = s->mMipAddr;
    d->mSurface = s->mSurface;
    d->mTextureFormat = s->mTextureFormat;
    d->mTexture = s->mTexture;
    d->mDebugLabel = s->mDebugLabel;
}

}  // namespace

ksys::frm::State<SystemWindow_02PAScreen>
    sStateAlbumSaveCheck("::StateID_AlbumSaveCheck",
                         &SystemWindow_02PAScreen::stateAlbumSaveCheckEnter,
                         &SystemWindow_02PAScreen::stateAlbumSaveCheckExec,
                         &SystemWindow_02PAScreen::stateAlbumSaveCheckExit,
                         &SystemWindow_02PAScreen::stateAlbumSaveCheckReceiveMessage);

ksys::frm::State<SystemWindow_02PAScreen>
    sStateContentSwitch("::StateID_ContentSwitch",
                        &SystemWindow_02PAScreen::stateContentSwitchEnter,
                        &SystemWindow_02PAScreen::stateContentSwitchExec,
                        &SystemWindow_02PAScreen::stateContentSwitchExit,
                        &SystemWindow_02PAScreen::stateContentSwitchReceiveMessage);

ksys::frm::State<SystemWindow_02PAScreen>
    sStateBookSaveCheck("::StateID_BookSaveCheck",
                        &SystemWindow_02PAScreen::stateBookSaveCheckEnter,
                        &SystemWindow_02PAScreen::stateBookSaveCheckExec,
                        &SystemWindow_02PAScreen::stateBookSaveCheckExit,
                        &SystemWindow_02PAScreen::stateBookSaveCheckReceiveMessage);

ksys::frm::State<SystemWindow_02PAScreen>
    sStateWaitAnimClose("::StateID_WaitAnimClose",
                        &SystemWindow_02PAScreen::stateWaitAnimCloseEnter,
                        &SystemWindow_02PAScreen::stateWaitAnimCloseExec,
                        &SystemWindow_02PAScreen::stateWaitAnimCloseExit,
                        &SystemWindow_02PAScreen::stateWaitAnimCloseReceiveMessage);

SystemWindow_02PAScreen::SystemWindow_02PAScreen(eui::LayoutEx* owner) : PartBase(owner) {}

SystemWindow_02PAScreen::~SystemWindow_02PAScreen() = default;

void SystemWindow_02PAScreen::init(sead::Heap* heap) {
    mPictureLoader.initPane(heap, mLayout, "P_CaptureNow_00");

    if (auto* pane = mLayout->GetPane()->FindPaneByName("P_CaptureNew_00", true))
        mCaptureNewMaterial = pane->GetMaterial();
    if (auto* pane = mLayout->GetPane()->FindPaneByName("P_Album_00", true))
        mAlbumMaterial = pane->GetMaterial();

    mFirstCaptureAnim = mLayout->tryCreateAnimatorAuto("FirstCapture", false);
    mChooseNowAnim = mLayout->tryCreateAnimatorAuto("ChooseNow", false);
    mChooseNewAnim = mLayout->tryCreateAnimatorAuto("ChooseNew", false);
    mContentCrossAnim = mLayout->tryCreateAnimatorAuto("ContentCross", false);
    mAlbumSaveOutAnim = mLayout->tryCreateAnimatorAuto("AlbumSaveOut", false);

    if (auto* screen = sead::DynamicCast<ScreenEx>(mOwnerScreen)) {
        mButtonL01 = screen->findButtonByPartsPath("Pa_SystemWindow_00/Pa_BtnL_01");
        mButtonR01 = screen->findButtonByPartsPath("Pa_SystemWindow_00/Pa_BtnR_01");
        if (mButtonL01)
            mButtonL01->SetActive(false);
        if (mButtonR01)
            mButtonR01->SetActive(false);
        mButtonL00 = screen->findButtonByPartsPath("Pa_SystemWindow_00/Pa_BtnL_00");
        mButtonR00 = screen->findButtonByPartsPath("Pa_SystemWindow_00/Pa_BtnR_00");
        if (mButtonL00)
            mButtonL00->SetActive(false);
        if (mButtonR00)
            mButtonR00->SetActive(false);
    }
}

void SystemWindow_02PAScreen::update() {
    mPictureLoader.update();
    mMessageTransceiver.run();
}

void SystemWindow_02PAScreen::openWithPicture(const PictureInfo& info) {
    if (info.mAlbumTextureData)
        setPictureAndTexts(info.mAlbumTextureData);

    mIsNew = info.mIsNew;

    if (info.mIsNew) {
        if (info.mPictureBookTextureData)
            updatePictureBookRegister(info.mPictureBookTextureData, info.mTargetName);
    } else {
        if (mChooseNewAnim)
            mChooseNewAnim->StopAtMin();
        if (mFirstCaptureAnim)
            mFirstCaptureAnim->StopAtMin();
    }

    if (mContentCrossAnim)
        mContentCrossAnim->StopAtMin();

    requestOpen(true);
}

// NON_MATCHING: codegen only. The original copies the fields that precede the NVN texture of
// agl::TextureData with a single memory copy; our agl model aliases the texture and its byte size
// with a union, so the implicit copy assignment is deleted and the same fields are assigned one by
// one. The layout message set string is also materialised from a different data offset.
void SystemWindow_02PAScreen::setPictureAndTexts(agl::TextureData* texture_data) {
    if (auto* material = mAlbumMaterial) {
        copyTextureData(mAlbumTextureData, *texture_data);

        NVNtextureView view;
        nvnTextureViewSetDefaults(&view);
        nvnTextureViewSetFormat(&view, NVN_FORMAT_RGBA8_SRGB);
        mAlbumTextureData.updateNVNtextureView(&view);

        eui::SetupTextureInfoByAglTextureData(&mAlbumTextureInfo, mAlbumTextureData, nullptr);
        materialTexMap(material)->mTexture = &mAlbumTextureInfo;
    }

    if (mAlbumSaveOutAnim)
        mAlbumSaveOutAnim->StopAtMin();

    eui::MessageString message;
    getMessage(sMessageSet, "0009", message);
    setWidgetString_0(mLayout, "T_Text_00", message);
    getMessage(sMessageSet, "0010", message);
    setWidgetString_0(mButtonL01->getLayout(), "T_Btn_00", message);
    getMessage(sMessageSet, "0011", message);
    setWidgetString_0(mButtonR01->getLayout(), "T_Btn_00", message);
}

// NON_MATCHING: codegen only. Same texture data copy as setPictureAndTexts (field by field instead
// of one memory copy); the translation unit's static requester and message set strings and the
// SaveSystem singleton are also materialised from different data and GOT offsets.
void SystemWindow_02PAScreen::updatePictureBookRegister(agl::TextureData* texture_data,
                                                        const sead::SafeString& name) {
    if (auto* material = mCaptureNewMaterial) {
        copyTextureData(mCaptureNewTextureData, *texture_data);

        NVNtextureView view;
        nvnTextureViewSetDefaults(&view);
        nvnTextureViewSetFormat(&view, NVN_FORMAT_RGBA8_SRGB);
        mCaptureNewTextureData.updateNVNtextureView(&view);

        eui::SetupTextureInfoByAglTextureData(&mCaptureNewTextureInfo, mCaptureNewTextureData,
                                              nullptr);
        materialTexMap(material)->mTexture = &mCaptureNewTextureInfo;
    }

    sead::FormatFixedSafeString<128> flag_name("IsRegisteredPictureBook_%s", name.cstr());
    mIsNotRegistered = !ksys::gdt::getBoolByKey(flag_name, false);

    eui::MessageString message;
    if (mIsNotRegistered) {
        if (mChooseNewAnim)
            mChooseNewAnim->StopAtMin();
        if (mFirstCaptureAnim)
            mFirstCaptureAnim->StopAtMin();

        getMessage(sMessageSet, "0012", message);
        setWidgetString_0(mLayout, "T_Text_00", message);
        getItemNameMessage(name, message);
        setWidgetString_0(mButtonR00->getLayout(), "T_Btn_00", message);
        return;
    }

    if (mFirstCaptureAnim)
        mFirstCaptureAnim->StopAtMin();
    if (mChooseNewAnim)
        mChooseNewAnim->StopAtMin();

    sead::FixedSafeString<64> path;
    sead::FixedSafeString<64> picture_book_name;
    if (SaveSystem::instance()->getPictureBookPicturePath(&path, &picture_book_name, name) >= 1) {
        PictureLoader::LoadArg arg;
        arg.mPath = path;
        arg.mName = picture_book_name;
        arg.mSuffix = sRequester;
        arg.mDecodeParam = 1;
        arg.mTextureSlot = 0;
        mPictureLoader.requestLoad(arg);
    } else {
        sead::FormatFixedSafeString<128> fallback("UI/PictureBook/%s.jpg", name.cstr());
        PictureLoader::LoadArg arg;
        arg.mPath = path;
        arg.mName = fallback;
        arg.mSuffix = sRequester;
        arg.mDecodeParam = 1;
        arg.mTextureSlot = 0;
        mPictureLoader.requestLoad(arg);
    }

    getMessage(sMessageSet, "0013", message);
    setWidgetString_0(mLayout, "T_Text_00", message);
    getMessage(sMessageSet, "0014", message);
    setWidgetString_0(mButtonL00->getLayout(), "T_Btn_00", message);
    getMessage(sMessageSet, "0015", message);
    setWidgetString_0(mButtonR00->getLayout(), "T_Btn_00", message);
}

void SystemWindow_02PAScreen::stateAlbumSaveCheckEnter() {
    if (mButtonL01)
        mButtonL01->SetActive(true);
    if (mButtonR01)
        mButtonR01->SetActive(true);

    if (auto* camera = sead::DynamicCast<ScreenAppCamera>(mOwnerScreen))
        camera->moveBoxCursorByButton_(mButtonR01);
}

void SystemWindow_02PAScreen::stateAlbumSaveCheckExec() {}

void SystemWindow_02PAScreen::stateAlbumSaveCheckExit() {}

void SystemWindow_02PAScreen::stateContentSwitchEnter() {
    if (mButtonL00)
        mButtonL00->SetActive(false);
    if (mButtonR00)
        mButtonR00->SetActive(false);
    if (mButtonL01)
        mButtonL01->SetActive(false);
    if (mButtonR01)
        mButtonR01->SetActive(false);

    if (mAlbumSaveOutAnim && mAlbumSaveOutAnim->mRate != 0.0f)
        return;

    mContentCrossAnim->PlayAuto(1.0f);
}

void SystemWindow_02PAScreen::stateContentSwitchExec() {
    if (mAlbumSaveOutAnim && (mAlbumSaveOutAnim->mFlags & eui::Animator::Flag_FinishedProcessed)) {
        mContentCrossAnim->PlayAuto(1.0f);
        return;
    }

    if (mContentCrossAnim && (mContentCrossAnim->mFlags & eui::Animator::Flag_FinishedProcessed))
        mMessageTransceiver.changeState(&sStateBookSaveCheck);
}

void SystemWindow_02PAScreen::stateContentSwitchExit() {}

void SystemWindow_02PAScreen::stateBookSaveCheckEnter() {
    if (mButtonL00)
        mButtonL00->SetActive(!mIsNotRegistered);
    if (mButtonR00)
        mButtonR00->SetActive(true);

    if (auto* camera = sead::DynamicCast<ScreenAppCamera>(mOwnerScreen))
        camera->moveBoxCursorByButton_(mButtonR00);
}

void SystemWindow_02PAScreen::stateBookSaveCheckExit() {}

void SystemWindow_02PAScreen::stateWaitAnimCloseEnter() {
    if (mButtonL00)
        mButtonL00->SetActive(false);
    if (mButtonR00)
        mButtonR00->SetActive(false);
    if (mButtonL01)
        mButtonL01->SetActive(false);
    if (mButtonR01)
        mButtonR01->SetActive(false);

    if (mFirstCaptureAnim && mFirstCaptureAnim->mRate != 0.0f)
        setRenderLayerEnabled(1, true);
}

void SystemWindow_02PAScreen::stateWaitAnimCloseExec() {
    if ((mFirstCaptureAnim &&
         (mFirstCaptureAnim->mFlags & eui::Animator::Flag_FinishedProcessed)) ||
        (mChooseNewAnim && (mChooseNewAnim->mFlags & eui::Animator::Flag_FinishedProcessed)) ||
        (mChooseNowAnim && (mChooseNowAnim->mFlags & eui::Animator::Flag_FinishedProcessed)) ||
        (mAlbumSaveOutAnim && (mAlbumSaveOutAnim->mFlags & eui::Animator::Flag_FinishedProcessed)))
        requestClose(true);
}

void SystemWindow_02PAScreen::stateWaitAnimCloseExit() {}

void SystemWindow_02PAScreen::onScreenOpenStart() {
    mMessageTransceiver.changeState(&ksys::ui::sStateInit);
}

void SystemWindow_02PAScreen::onScreenCloseEnd() {
    mMessageTransceiver.changeState(&ksys::ui::sStateInit);
}

void SystemWindow_02PAScreen::onOpenEnd() {
    mMessageTransceiver.changeState(&sStateAlbumSaveCheck);
    setRenderLayerEnabled(1, false);
    mOwnerScreen->getButtonGroup()->mFlags |= eui::ButtonGroup::Flag_InputEnabled;
}

void SystemWindow_02PAScreen::onCloseStart() {
    if (mButtonL00)
        mButtonL00->SetActive(false);
    if (mButtonR00)
        mButtonR00->SetActive(false);
    if (mButtonL01)
        mButtonL01->SetActive(false);
    if (mButtonR01)
        mButtonR01->SetActive(false);

    setRenderLayerEnabled(1, true);
}

void SystemWindow_02PAScreen::onCloseEnd() {
    mPictureLoader.requestUnload();
}

}  // namespace uking::ui
