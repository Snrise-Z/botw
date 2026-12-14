#include "Game/UI/uiScreenAppCamera.h"

#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

void ScreenAppCamera::invoked1() {
    if (mPhotoDataSize == 0)
        return;

    const bool is_picture_book = m4179 && m417c;
    const sead::SafeString& name = is_picture_book ?
                                       static_cast<const sead::SafeString&>(mPhotoName) :
                                       sead::SafeString::cEmptyString;

    SaveSystem::instance()->saveAlbumPicture(mPhotoData, name, mPhotoDataSize);

    if (is_picture_book) {
        mCaptureLayout->startAnimCloseImpl_(false, true);
        m4102 = false;
        m408a = false;
        m41f0 = true;
    }

    countObtainedMemoryPhotos(mPhotoNum++);
}

void ScreenAppCamera::invoked2() {
    if (mPictureBookPhotoDataSize == 0)
        return;

    SaveSystem::instance()->registerPictureBookPhoto(
        mPictureBookPhotoData, static_cast<const sead::SafeString&>(mPhotoName),
        mPictureBookPhotoDataSize);
    selectPictureBookEntryByName(static_cast<const sead::SafeString&>(mPhotoName));
}

}  // namespace uking::ui
