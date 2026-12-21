#include "Game/Actor/Action/actionDownloadAlbum.h"

#include "Game/UI/uiUtils.h"

namespace uking::action {

DownloadAlbum::DownloadAlbum(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DownloadAlbum::~DownloadAlbum() = default;

bool DownloadAlbum::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DownloadAlbum::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
    uking::ui::notifyAppToolDownloadEnd();
}

void DownloadAlbum::leave_() {
    ksys::act::ai::Action::leave_();
}

void DownloadAlbum::loadParams_() {}

void DownloadAlbum::calc_() {
    if (uking::ui::isAlbumDownloadDone())
        setFinished();

    if (mState == 0) {
        mState = 1;
    } else if (mState == 1) {
        uking::ui::startAlbumDownload();
        ++mState;
    }
}

}  // namespace uking::action
