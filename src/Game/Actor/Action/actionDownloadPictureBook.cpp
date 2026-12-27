#include "Game/Actor/Action/actionDownloadPictureBook.h"

#include "Game/UI/uiUtils.h"

namespace uking::ui {
void startPictureBookDownload();
bool isPictureBookDownloadDone();
}  // namespace uking::ui

namespace uking::action {

DownloadPictureBook::DownloadPictureBook(const InitArg& arg) : ksys::act::ai::Action(arg) {}

DownloadPictureBook::~DownloadPictureBook() = default;

bool DownloadPictureBook::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void DownloadPictureBook::enter_(ksys::act::ai::InlineParamPack* params) {
    mState = 0;
    uking::ui::notifyAppToolDownloadEnd();
}

void DownloadPictureBook::leave_() {
    ksys::act::ai::Action::leave_();
}

void DownloadPictureBook::loadParams_() {}

void DownloadPictureBook::calc_() {
    if (mState == 2 && uking::ui::isPictureBookDownloadDone())
        setFinished();

    if (mState == 0) {
        mState = 1;
    } else if (mState == 1) {
        uking::ui::startPictureBookDownload();
        ++mState;
    }
}

}  // namespace uking::action
