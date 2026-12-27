#include "Game/UI/uiItemSpIconPart.h"

#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

void ItemSpIconPart::init(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;
    mTexPatternAnim = mLayout->createAnimatorAuto("TexPattern", false);
}

// NON_MATCHING: the two animation states are compared in the opposite order, and the
// compiler reuses the pattern animator across the paths that skip opening the layout.
void ItemSpIconPart::setFrame(f32 frame) {
    if (!mTexPatternAnim)
        return;

    if (frame < 0.0f) {
        close();
        return;
    }

    if (mLayout->mAnimState == 0 || mLayout->mAnimState == 3 ||
        (mLayout->mAnimatorLoop && !mLayout->mAnimatorLoop->mEnabled)) {
        mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
    }
    mTexPatternAnim->Stop(frame);
}

void ItemSpIconPart::close() {
    if (mLayout && (mLayout->mAnimState == 1 || mLayout->mAnimState == 2))
        mLayout->startAnimCloseImpl_(false, true);
}

}  // namespace uking::ui
