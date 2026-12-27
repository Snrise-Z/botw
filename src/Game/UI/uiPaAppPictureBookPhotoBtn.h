#pragma once

#include "Game/UI/uiPictureLoader.h"
#include "Game/UI/uiSlideObjectContent.h"

namespace uking::ui {

/// A selectable thumbnail in the picture book's category list.
class PaAppPictureBookPhotoBtn : public SlideObjectContent {
    SEAD_RTTI_OVERRIDE(PaAppPictureBookPhotoBtn, SlideObjectContent)
public:
    ~PaAppPictureBookPhotoBtn() override;

    void init(sead::Heap* heap) override;
    void finalize() override;
    void update() override;
    void refresh() override;
    void releaseContent() override;
    void onEnterView() override;
    void onLeaveView() override;
    void onButtonOnStart() override;
    void onButtonDownStart() override;

private:
    PictureLoader mPictureLoader;          // 0x48
    eui::Animator* mHatenaAnim = nullptr;  // 0x330
    eui::Animator* mNewAnim = nullptr;     // 0x338
    eui::Animator* mBornAnim = nullptr;    // 0x340
    eui::Animator* mDLCAnim = nullptr;     // 0x348
};
KSYS_CHECK_SIZE_NX150(PaAppPictureBookPhotoBtn, 0x350);

}  // namespace uking::ui
