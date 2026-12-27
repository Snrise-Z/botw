#include "Game/UI/uiAlbumPhotoContent.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"

namespace uking::ui {

namespace {
const sead::SafeString sAreaWidget("T_Area_00");
const sead::SafeString sAlbumNameWidget("T_Name_00");
}  // namespace

AlbumPhotoContent::~AlbumPhotoContent() = default;

// NON_MATCHING: the compiler addresses both widget names relative to the first name instead
// of the album's shared static data, swapping the registers for that base and the empty string.
void AlbumPhotoContent::onLeaveView() {
    mPictureLoader.mLoader.requestUnload();
    setWidgetString(mLayout, sAreaWidget, sead::SafeString::cEmptyString);
    setWidgetString(mLayout, sAlbumNameWidget, sead::SafeString::cEmptyString);
    if (mStateAnim)
        mStateAnim->StopAtMin();
}

}  // namespace uking::ui
