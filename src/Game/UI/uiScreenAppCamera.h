#pragma once

#include <prim/seadSafeString.h>
#include "Game/UI/uiScreenEx.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace nn::ui2d {
class AnimTransform;
}  // namespace nn::ui2d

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

    nn::ui2d::AnimTransform* mAnimTransform = nullptr;  // 0x3628

    u8 _3630[0x3688 - 0x3630];  // 0x3630

    /// Layout that displays the captured picture in the corner of the screen.
    eui::LayoutEx* mCaptureLayout = nullptr;  // 0x3688

    u8 _3690[0x36e8 - 0x3690];  // 0x3690

    /// Number of frames the capture preview has been drawn for.
    s32 mSomething36e8 = 0;  // 0x36e8
    s32 _36ec = 0;           // 0x36ec
    /// Number of pictures taken in this camera session.
    s32 mPhotoNum = 0;  // 0x36f0

    u8 _36f4[0x4018 - 0x36f4];  // 0x36f4

    bool m4018 = false;  // 0x4018
    bool m4019 = false;  // 0x4019
    bool m401a = false;  // 0x401a
    u8 _401b;

    /// Pointer to the captured picture data passed to the save system.
    const u8* mPhotoData = nullptr;  // 0x4020
    s32 mPhotoDataSize = 0;          // 0x4028
    u8 _402c[4];

    /// Pointer to the captured picture data passed to the picture book.
    const u8* mPictureBookPhotoData = nullptr;  // 0x4030
    s32 mPictureBookPhotoDataSize = 0;          // 0x4038
    u8 _403c[0x408a - 0x403c];

    bool m408a = false;  // 0x408a
    u8 _408b[0x4102 - 0x408b];

    bool m4102 = false;  // 0x4102
    u8 _4103[0x4179 - 0x4103];

    bool m4179 = false;  // 0x4179
    u16 _417a;
    bool m417c = false;  // 0x417c

    u8 _417d[0x4198 - 0x417d];

    /// Name of the photo actor used when saving the captured picture.
    sead::FixedSafeString<64> mPhotoName;  // 0x4198

    bool m41f0 = false;  // 0x41f0

    u8 _41f1[0x44e0 - 0x41f1];
};
KSYS_CHECK_SIZE_NX150(ScreenAppCamera, 0x44e0);

}  // namespace uking::ui
