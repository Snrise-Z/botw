#include "Game/UI/uiPaAppPictureBookPhotoBtn.h"

namespace uking::ui {

PaAppPictureBookPhotoBtn::~PaAppPictureBookPhotoBtn() = default;

void PaAppPictureBookPhotoBtn::releaseContent() {
    mPictureLoader.requestUnload();
}

void PaAppPictureBookPhotoBtn::onLeaveView() {
    mPictureLoader.requestUnload();
}

}  // namespace uking::ui
