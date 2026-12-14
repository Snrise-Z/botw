#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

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
    virtual void waitReceiveMessage();
    virtual void shootingEnter();
    virtual void shootingRun();
    virtual void shootingLeave();
    virtual void shootingReceiveMessage();
    virtual void checkPictureEnter();
    virtual void checkPictureRun();
    virtual void checkPictureLeave();
    virtual void checkPictureReceiveMessage();
    virtual void m166_null();

private:
    u8 _3610[0x18];  // 0x3610

    /// The "Full" animator created for the screen layout.
    eui::Animator* mFullAnim = nullptr;  // 0x3628

    u8 _3630[0x3688 - 0x3630];  // 0x3630

    /// The "Pa_Focus_00" parts layout, which contains the target name (T_Name_00) and number
    /// (T_Num_00) panes.
    eui::LayoutEx* mFocusLayout = nullptr;  // 0x3688

    u8 _3690[0x36e8 - 0x3690];  // 0x3690

    /// Countdown before the capture textures are drawn; they are drawn when it reaches zero.
    s32 mCaptureCountdown = 0;  // 0x36e8
    s32 _36ec = 0;              // 0x36ec
    /// Number of pictures taken in this camera session.
    s32 mPhotoNum = 0;  // 0x36f0

    u8 _36f4[0x4018 - 0x36f4];  // 0x36f4

    u8 _4018 = 0;  // 0x4018
    u8 _4019 = 0;  // 0x4019
    u8 _401a = 0;  // 0x401a
    u8 _401b = 0;  // 0x401b

    /// Pointer to the captured picture data passed to the save system.
    const u8* mPhotoData = nullptr;  // 0x4020
    s32 mPhotoDataSize = 0;          // 0x4028
    u8 _402c[4];                     // 0x402c

    /// Pointer to the captured picture data passed to the picture book.
    const u8* mPictureBookPhotoData = nullptr;  // 0x4030
    s32 mPictureBookPhotoDataSize = 0;          // 0x4038
    u8 _403c[0x408a - 0x403c];                  // 0x403c

    /// Whether the current sensor target's picture is missing from the album.
    bool mAlbumPictureNotFound = false;  // 0x408a
    u8 _408b[0x4102 - 0x408b];           // 0x408b

    /// Previous value of mAlbumPictureNotFound, copied before the target update.
    bool mPrevAlbumPictureNotFound = false;  // 0x4102
    u8 _4103[0x4179 - 0x4103];               // 0x4103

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

    u8 _41f1[0x44e0 - 0x41f1];  // 0x41f1
};
KSYS_CHECK_SIZE_NX150(ScreenAppCamera, 0x44e0);

}  // namespace uking::ui
