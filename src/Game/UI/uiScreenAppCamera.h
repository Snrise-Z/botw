#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadDelegate.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/UI/uiControlGuidePart.h"
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Graphics/aglTextureSampler.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"
#include "common/aglGPUMemAddr.h"
#include "common/aglRenderBuffer.h"
#include "common/aglRenderTarget.h"
#include "common/aglTextureData.h"

namespace ksys {
class Message;
}

namespace sead {
class Heap;
}

namespace nn::ui2d {
class Pane;
class ResourceAccessor;
}  // namespace nn::ui2d

namespace eui {
class Animator;
class LayoutEx;
class TextBoxEx;
}  // namespace eui

namespace uking::ui {

class PartBase;
class SystemWindow_02PAScreen;

/// The camera rune app. It shows the Sheikah Slate's camera view and lets the player take photos
/// (album pictures) and register them in the picture book.
class ScreenAppCamera : public ScreenEx {
    SEAD_RTTI_OVERRIDE(ScreenAppCamera, ScreenEx)

public:
    ScreenAppCamera();
    ~ScreenAppCamera() override;

    /// The first delegate invoked after a picture has been captured: saves the photo to the album.
    void invoked1();
    /// The second delegate invoked after a picture has been captured: registers it in the picture
    /// book.
    void invoked2();

    // New virtual functions introduced by this screen (after the inherited ScreenEx virtuals).
    virtual void waitEnter();
    virtual void waitRun();
    virtual void waitLeave();
    virtual bool waitReceiveMessage(const ksys::Message& message);
    virtual void shootingEnter();
    virtual void shootingRun();
    virtual void shootingLeave();
    virtual bool shootingReceiveMessage(const ksys::Message& message);
    virtual void checkPictureEnter();
    virtual void checkPictureRun();
    virtual void checkPictureLeave();
    virtual bool checkPictureReceiveMessage(const ksys::Message& message);
    virtual void m166_null();

    const char* getLayoutName_() const override;
    void doBuildLayout_(const sead::SafeStringBase<char>& name,
                        nn::ui2d::ResourceAccessor* accessor) override;
    void initializeImpl(sead::Heap* heap) override;
    void onUpdate() override;

    void updateTargetDetectFrame();
    void updateZoom();
    void setControlGuideForMode(s32 mode, bool a);
    void calledFromM159();
    void updateTargetNameAndRegisteredIcon();
    void updateSensorTargetInfo();

    /// Encodes @a texture_data as a JPEG picture and returns its size, or 0 on failure.
    /// @a buffer_size is the capacity of the destination buffer, which the caller passes as both
    /// @a buffer and @a destination; the encoder writes to @a destination.
    static s32 encodeTextureToJpeg(u8* buffer, u8* destination,
                                   const agl::TextureData& texture_data, s32 buffer_size);

private:
    /// One pane that takes part in the camera's target detection, together with the size the
    /// target hint is drawn with.
    struct DetectPane {
        nn::ui2d::Pane* pane = nullptr;  // 0x00
        f32 width = 0;                   // 0x08
        f32 height = 0;                  // 0x0c
    };

    SystemWindow_02PAScreen* mCapturePart = nullptr;  // 0x3610
    eui::Animator* mShotInAnim = nullptr;             // 0x3618
    eui::Animator* mShotOutAnim = nullptr;            // 0x3620
    /// The "Full" animator created for the screen layout.
    eui::Animator* mFullAnim = nullptr;   // 0x3628
    eui::Animator* mZoomAnim = nullptr;   // 0x3630
    eui::Animator* mUIoffAnim = nullptr;  // 0x3638

    /// The camera zoom level (0 = wide, 1 = fully zoomed in).
    f32 mCameraZoom = 0;  // 0x3640
    /// The zoom delta that is integrated into mCameraZoom every frame.
    f32 mZoomVelocity = 0;  // 0x3644
    /// The sound link handle of the currently playing zoom loop.
    xlink2::HandleSLink mZoomSoundHandle;  // 0x3648

    /// Transceiver id of the camera actor the zoom level is sent to.
    ksys::MesTransceiverId mCameraActorTransceiverId;  // 0x3658
    u8 _3670[0x3688 - 0x3670];                         // 0x3670

    /// The "Pa_Focus_00" parts layout, which contains the target name (T_Name_00) and number
    /// (T_Num_00) panes.
    eui::LayoutEx* mFocusLayout = nullptr;  // 0x3688
    /// The "New" animator of the focus layout.
    eui::Animator* mFocusAnim = nullptr;  // 0x3690

    /// The panes of the focus layout that take part in target detection.
    sead::PtrArray<DetectPane> mDetectPanes;  // 0x3698
    u8 _36a8[0x36b8 - 0x36a8];                // 0x36a8

    /// The "N_Limit_00" pane, which defines the camera's detect area.
    nn::ui2d::Pane* mLimitPane = nullptr;  // 0x36b8
    /// The root pane of the focus layout; its position follows the detected target.
    nn::ui2d::Pane* mFocusRootPane = nullptr;  // 0x36c0
    /// The "N_Offset_00" pane of the focus layout.
    nn::ui2d::Pane* mOffsetPane = nullptr;  // 0x36c8
    /// The "T_Name_01" text box, which shows the target's name.
    eui::TextBoxEx* mTargetNameTextBox = nullptr;  // 0x36d0
    /// The "N_ChallengeText_00" pane.
    nn::ui2d::Pane* mChallengeTextPane = nullptr;  // 0x36d8
    f32 mChallengeTextX = 0;                       // 0x36e0
    f32 mChallengeTextY = 0;                       // 0x36e4

    /// Countdown before the capture textures are drawn; they are drawn when it reaches zero.
    s32 mCaptureCountdown = 0;  // 0x36e8
    /// Number of frames the shot animation has been finished.
    s32 mShotEndFrames = 0;  // 0x36ec
    /// Number of pictures taken in this camera session.
    s32 mPhotoNum = 0;  // 0x36f0
    u8 _36f4[4];        // 0x36f4

    /// The texture the camera view is captured into, and the objects that render into and read it.
    agl::TextureData mCaptureTextureData;         // 0x36f8
    agl::RenderTargetColor mCaptureRenderTarget;  // 0x3820
    agl::RenderBuffer mCaptureRenderBuffer;       // 0x3998
    agl::TextureSampler mCaptureTextureSampler;   // 0x3a00
    agl::GPUMemAddrBase mCaptureMemAddr;          // 0x3b70

    /// The texture the picture-book picture is captured into, and its render objects.
    agl::TextureData mPictureBookTextureData;         // 0x3b88
    agl::RenderTargetColor mPictureBookRenderTarget;  // 0x3cb0
    agl::RenderBuffer mPictureBookRenderBuffer;       // 0x3e28
    agl::TextureSampler mPictureBookTextureSampler;   // 0x3e90
    agl::GPUMemAddrBase mPictureBookMemAddr;          // 0x4000

    /// Set while the shutter is being released; cleared once the picture has been captured.
    bool mShotInProgress = false;  // 0x4018
    /// Whether the capture gate was enabled when the shutter was released.
    bool mCaptureGateWasEnabled = false;  // 0x4019
    /// Whether the captured picture also has a picture-book picture.
    bool mCapturePictureBookPhoto = false;  // 0x401a
    u8 _401b = 0;                           // 0x401b

    /// Pointer to the captured picture data passed to the save system.
    u8* mPhotoData = nullptr;  // 0x4020
    s32 mPhotoDataSize = 0;    // 0x4028
    u8 _402c[4];               // 0x402c

    /// Pointer to the captured picture data passed to the picture book.
    u8* mPictureBookPhotoData = nullptr;  // 0x4030
    s32 mPictureBookPhotoDataSize = 0;    // 0x4038
    u8 _403c[4];                          // 0x403c

    /// Invoked when the player confirms saving the picture to the album.
    sead::Delegate<ScreenAppCamera> mAlbumSaveDelegate;  // 0x4040
    /// Invoked when the player confirms registering the picture in the picture book.
    sead::Delegate<ScreenAppCamera> mPictureBookRegisterDelegate;  // 0x4060

    /// Whether the controls show the selfie layout instead of the normal one.
    bool mSelfyMode = false;    // 0x4080
    u8 _4081[0x4088 - 0x4081];  // 0x4081

    /// Whether the current target is a picture-book (compendium) target.
    bool mIsPictureBookTarget = false;  // 0x4088
    /// Whether the current target's picture is registered in the picture book.
    bool mTargetRegistered = false;  // 0x4089
    /// Whether the current target's picture is missing from the album.
    bool mAlbumPictureNotFound = false;  // 0x408a
    /// Unused by the decompiled code; always copied together with the other target flags.
    bool mIsPictureBookPhotoNew = false;  // 0x408b
    /// Whether the current target is a picture-book photo.
    bool mTargetIsPictureBookPhoto = false;  // 0x408c
    u8 _408d[3];                             // 0x408d

    /// The target's detect rectangle.
    f32 mTargetDetectLeft = 0;    // 0x4090
    f32 mTargetDetectTop = 0;     // 0x4094
    f32 mTargetDetectRight = 0;   // 0x4098
    f32 mTargetDetectBottom = 0;  // 0x409c
    /// The id of the currently detected target, or -1 when there is none.
    s32 mTargetDetectId = -1;  // 0x40a0
    u8 _40a4[4];               // 0x40a4

    /// Name of the current target.
    sead::FixedSafeString<64> mTargetName;  // 0x40a8
    u8 _4100[0x4102 - 0x4100];              // 0x4100

    /// Previous value of mAlbumPictureNotFound, copied before the target update.
    bool mPrevAlbumPictureNotFound = false;  // 0x4102
    u8 _4103[0x4118 - 0x4103];               // 0x4103

    /// Set when the target's name and registration state have to be refreshed.
    s32 mDisplayedTargetId = 0;  // 0x4118
    u8 _411c[0x4178 - 0x411c];   // 0x411c

    /// Snapshot of the target's state that was taken when the picture was captured. The layout
    /// mirrors the target state at 0x4088, followed by the name of the captured picture.
    bool mFocusIsPictureBookTarget = false;  // 0x4178
    /// Pa_Focus snapshot of whether the target's picture is registered in the picture book.
    bool mFocusRegistered = false;             // 0x4179
    bool mFocusPictureNotFound = false;        // 0x417a
    bool mFocusIsPictureBookPhotoNew = false;  // 0x417b
    /// Pa_Focus snapshot of whether the target is a picture-book photo.
    bool mFocusPictureBookPhoto = false;  // 0x417c
    u8 _417d[3];                          // 0x417d
    f32 mFocusDetectLeft = 0;             // 0x4180
    f32 mFocusDetectTop = 0;              // 0x4184
    f32 mFocusDetectRight = 0;            // 0x4188
    f32 mFocusDetectBottom = 0;           // 0x418c
    s32 mFocusDetectId = -1;              // 0x4190
    u8 _4194[4];                          // 0x4194

    /// Name of the photo actor used when saving the captured picture.
    sead::FixedSafeString<64> mPhotoName;  // 0x4198

    /// Set to re-run the album picture registration check for the current target.
    bool mRequestAlbumRegistration = false;  // 0x41f0

    u8 _41f1[0x4350 - 0x41f1];  // 0x41f1

    /// The camera's detect area.
    f32 mDetectAreaLeft = 0;    // 0x4350
    f32 mDetectAreaTop = 0;     // 0x4354
    f32 mDetectAreaRight = 0;   // 0x4358
    f32 mDetectAreaBottom = 0;  // 0x435c
    /// Target hint value used by the focus layout animation.
    f32 mFocusAnimValue = 0;  // 0x4360

    u8 _4364[4];  // 0x4364

    /// The control guide at the bottom of the screen.
    ControlGuidePart mControlGuidePart;  // 0x4368

    /// The "Pa_ScanningLine_00" parts layout and its animators.
    eui::LayoutEx* mScanningLineLayout = nullptr;  // 0x44c0
    eui::Animator* mLogoInAnim = nullptr;          // 0x44c8
    eui::Animator* mGuidePosAnim = nullptr;        // 0x44d0

    /// Set by onOpenStart and cleared by onUpdate once the screen is no longer opening.
    bool mOpenStarted = false;  // 0x44d8
    u8 _44d9[0x44e0 - 0x44d9];  // 0x44d9
};
KSYS_CHECK_SIZE_NX150(ScreenAppCamera, 0x44e0);

}  // namespace uking::ui
