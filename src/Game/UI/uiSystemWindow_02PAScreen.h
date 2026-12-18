#pragma once

#include <basis/seadTypes.h>
#include <common/aglTextureData.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiPartBase.h"
#include "Game/UI/uiPictureLoader.h"
#include "KingSystem/System/UI/ui2dTextureInfo.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Material;
}

namespace eui {
class AnimButton;
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

/// The window the camera app shows after a picture has been captured. It asks whether the picture
/// should be saved to the album and, if the picture is new, whether it should be registered in the
/// picture book.
class SystemWindow_02PAScreen : public PartBase {
    NN_RUNTIME_TYPEINFO(PartBase)

public:
    /// The pictures and the target name that the window displays.
    struct PictureInfo {
        /// The picture shown on the album pane.
        agl::TextureData* mAlbumTextureData = nullptr;  // 0x00
        /// Whether the picture was just captured.
        bool mIsNew = false;  // 0x08
        /// The picture that is registered in the picture book.
        agl::TextureData* mPictureBookTextureData = nullptr;  // 0x10
        /// Name of the target the picture shows; used to query the picture book.
        sead::SafeString mTargetName;  // 0x18
    };
    KSYS_CHECK_SIZE_NX150(PictureInfo, 0x28);

    explicit SystemWindow_02PAScreen(eui::LayoutEx* owner);
    ~SystemWindow_02PAScreen() override;

    virtual void init(sead::Heap* heap);
    virtual void update();

    void onOpenEnd() override;
    void onCloseStart() override;
    void onCloseEnd() override;
    void onScreenOpenStart() override;
    void onScreenCloseEnd() override;

    /// Opens the window and shows the pictures in @a info.
    void openWithPicture(const PictureInfo& info);

    /// Copies @a texture_data into the window's texture data and assigns it to the album pane.
    void setPictureAndTexts(agl::TextureData* texture_data);

    /// Refreshes the picture book registration state of the target, starts loading its picture book
    /// picture and sets up the picture book pane and its texts.
    void updatePictureBookRegister(agl::TextureData* texture_data, const sead::SafeString& name);

    virtual void stateAlbumSaveCheckEnter();
    virtual void stateAlbumSaveCheckExec();
    virtual void stateAlbumSaveCheckExit();
    virtual bool stateAlbumSaveCheckReceiveMessage(const ksys::Message& message);

    virtual void stateContentSwitchEnter();
    virtual void stateContentSwitchExec();
    virtual void stateContentSwitchExit();
    virtual bool stateContentSwitchReceiveMessage(const ksys::Message& message);

    virtual void stateBookSaveCheckEnter();
    virtual void stateBookSaveCheckExec();
    virtual void stateBookSaveCheckExit();
    virtual bool stateBookSaveCheckReceiveMessage(const ksys::Message& message);

    virtual void stateWaitAnimCloseEnter();
    virtual void stateWaitAnimCloseExec();
    virtual void stateWaitAnimCloseExit();
    virtual bool stateWaitAnimCloseReceiveMessage(const ksys::Message& message);

private:
    nn::ui2d::Material* mCaptureNewMaterial = nullptr;  // 0x130
    nn::ui2d::Material* mAlbumMaterial = nullptr;       // 0x138
    eui::Animator* mFirstCaptureAnim = nullptr;         // 0x140
    eui::Animator* mChooseNowAnim = nullptr;            // 0x148
    eui::Animator* mChooseNewAnim = nullptr;            // 0x150
    eui::Animator* mContentCrossAnim = nullptr;         // 0x158
    eui::Animator* mAlbumSaveOutAnim = nullptr;         // 0x160
    eui::AnimButton* mButtonL01 = nullptr;              // 0x168
    eui::AnimButton* mButtonR01 = nullptr;              // 0x170
    eui::AnimButton* mButtonL00 = nullptr;              // 0x178
    eui::AnimButton* mButtonR00 = nullptr;              // 0x180
    nn::ui2d::TextureInfo mAlbumTextureInfo;            // 0x188
    nn::ui2d::TextureInfo mCaptureNewTextureInfo;       // 0x1a0
    agl::TextureData mAlbumTextureData;                 // 0x1b8
    agl::TextureData mCaptureNewTextureData;            // 0x2e0
    PictureLoader mPictureLoader;                       // 0x408
    /// Whether the picture was just captured.
    bool mIsNew = false;  // 0x6f0
    /// Whether the target's picture is missing from the picture book.
    bool mIsNotRegistered = false;  // 0x6f1

public:
    /// Invoked when the player confirms saving the picture to the album.
    sead::IDelegate* mAlbumSaveDelegate = nullptr;  // 0x6f8
    /// Invoked when the player confirms registering the picture in the picture book.
    sead::IDelegate* mPictureBookRegisterDelegate = nullptr;  // 0x700
};
KSYS_CHECK_SIZE_NX150(SystemWindow_02PAScreen, 0x708);

}  // namespace uking::ui
