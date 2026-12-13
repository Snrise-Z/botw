#include "Game/UI/uiSlideObject.h"

namespace uking::ui {

void SlideObject::onSetupLayout(bool immediate) {}

void SlideObject::onSetupLayout2(bool immediate) {}

void SlideObject::onRefreshContents() {}

void SlideObject::onReleaseContents() {}

void SlideObject::onCursorSettled() {}

void SlideObject::onOpenStart() {}

void SlideObject::onOpenEnd() {}

void SlideObject::onCloseStart() {}

void SlideObject::onCloseEnd() {}

bool SlideObject::isOpened() const {
    return mOpenState == 2;
}

void SlideObject::requestOpen(s32 state) {
    if (state >= mRequestOpenState)
        mRequestOpenState = state;
}

void SlideObject::requestClose(s32 state) {
    if (state >= mRequestOpenState)
        mRequestOpenState = state;
}

}  // namespace uking::ui
