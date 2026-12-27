#pragma once

#include "Game/UI/uiAlbumPictureLoader.h"
#include "Game/UI/uiSlideObjectContent.h"

namespace uking::ui {

/// A full-size photo on the album's detail page.
class AlbumPhotoContent : public SlideObjectContent {
    SEAD_RTTI_OVERRIDE(AlbumPhotoContent, SlideObjectContent)
public:
    ~AlbumPhotoContent() override;

    void init(sead::Heap* heap) override;
    void finalize() override;
    void update() override;
    void refresh() override;
    void releaseContent() override;
    void onEnterView() override;
    void onLeaveView() override;
    void onButtonDownStart() override;

private:
    AlbumPictureLoader mPictureLoader;     // 0x48
    eui::Animator* mStateAnim = nullptr;   // 0x348
    eui::Animator* mMemoryAnim = nullptr;  // 0x350
};
KSYS_CHECK_SIZE_NX150(AlbumPhotoContent, 0x358);

}  // namespace uking::ui
