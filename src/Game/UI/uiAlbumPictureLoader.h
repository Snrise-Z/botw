#pragma once

#include "Game/UI/uiPictureLoader.h"

namespace uking::ui {

/// The album uses the same capture controls for the thumbnails and the full-size photos.
struct AlbumPictureLoader {
    PictureLoader mLoader;
    eui::Animator* mTypeAnim = nullptr;
    eui::Animator* mBrokenAnim = nullptr;
    bool mIsMemoryPhoto = false;
    bool mIsThumbnail = false;
};
KSYS_CHECK_SIZE_NX150(AlbumPictureLoader, 0x300);

}  // namespace uking::ui
