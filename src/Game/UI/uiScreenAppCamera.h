#pragma once

#include <container/seadPtrArray.h>
#include <prim/seadSafeString.h>
#include <xlink2/xlink2HandleSLink.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Thread/MessageTransceiverId.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class Message;
}

namespace nn::ui2d {
class Pane;
}  // namespace nn::ui2d

namespace eui {
class Animator;
class LayoutEx;
class TextBoxEx;
}  // namespace eui

namespace uking::ui {

class PartBase;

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

    void updateTargetDetectFrame();
    void updateZoom();
    void setControlGuideForMode(s32 mode, bool a);
    void calledFromM159();
    void updateTargetNameAndRegisteredIcon();

private:
    /// One pane that takes part in the camera's target detection, together with the size the
    /// target hint is drawn with.
    struct DetectPane {
        nn::ui2d::Pane* pane = nullptr;  // 0x00
        f32 width = 0;                   // 0x08
        f32 height = 0;                  // 0x0c
    };

    PartBase* mCapturePart = nullptr;       // 0x3610
    eui::Animator* mShotInAnim = nullptr;   // 0x3618
    eui::Animator* mShotOutAnim = nullptr;  // 0x3620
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

    u8 _36f4[0x4018 - 0x36f4];  // 0x36f4

    /// Set while the shutter is being released; cleared once the picture has been captured.
    bool mShotInProgress = false;  // 0x4018
    /// Whether the capture gate was enabled when the shutter was released.
    bool mCaptureGateWasEnabled = false;  // 0x4019
    u8 _401a = 0;                         // 0x401a
    u8 _401b = 0;                         // 0x401b

    /// Pointer to the captured picture data passed to the save system.
    const u8* mPhotoData = nullptr;  // 0x4020
    s32 mPhotoDataSize = 0;          // 0x4028
    u8 _402c[4];                     // 0x402c

    /// Pointer to the captured picture data passed to the picture book.
    const u8* mPictureBookPhotoData = nullptr;  // 0x4030
    s32 mPictureBookPhotoDataSize = 0;          // 0x4038
    u8 _403c[0x4080 - 0x403c];                  // 0x403c

    /// Whether the controls show the selfie layout instead of the normal one.
    bool mSelfyMode = false;    // 0x4080
    u8 _4081[0x4088 - 0x4081];  // 0x4081

    bool _4088 = false;  // 0x4088
    /// Whether the current target's picture is registered in the picture book.
    bool mTargetRegistered = false;  // 0x4089
    /// Whether the current target's picture is missing from the album.
    bool mAlbumPictureNotFound = false;  // 0x408a
    bool _408b = false;                  // 0x408b
    /// Whether the current target is a picture-book photo.
    bool mTargetIsPictureBookPhoto = false;  // 0x408c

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
    u8 _411c[0x4179 - 0x411c];   // 0x411c

    /// Pa_Focus snapshot of whether the target's picture is registered in the picture book.
    bool mFocusRegistered = false;  // 0x4179
    u16 _417a;                      // 0x417a
    /// Pa_Focus snapshot of whether the target is a picture-book photo.
    bool mFocusPictureBookPhoto = false;  // 0x417c

    u8 _417d[0x4198 - 0x417d];  // 0x417d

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

    u8 _4364[0x4368 - 0x4364];  // 0x4364
    u8 _4368[0x44e0 - 0x4368];  // 0x4368 (ControlGuidePart)
};
KSYS_CHECK_SIZE_NX150(ScreenAppCamera, 0x44e0);

}  // namespace uking::ui
