#include "Game/UI/uiScreenAppCamera.h"

#include "Game/Save/SaveSystem.h"
#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

void ScreenAppCamera::invoked1() {
    if (mPhotoDataSize == 0)
        return;

    const bool is_picture_book = mFocusRegistered && mFocusPictureBookPhoto;
    const sead::SafeString& name = is_picture_book ?
                                       static_cast<const sead::SafeString&>(mPhotoName) :
                                       sead::SafeString::cEmptyString;

    SaveSystem::instance()->saveAlbumPicture(mPhotoData, name, mPhotoDataSize);

    if (is_picture_book) {
        mFocusLayout->startAnimCloseImpl_(false, true);
        mPrevAlbumPictureNotFound = false;
        mAlbumPictureNotFound = false;
        mRequestAlbumRegistration = true;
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
