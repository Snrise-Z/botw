#include "Game/UI/uiCheckAnimPart.h"

#include <prim/seadSafeString.h>
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_Pane.h"

namespace uking::ui {

namespace {
const sead::SafeString sCheckAnim("Check");
}

CheckAnimPart::CheckAnimPart() = default;

CheckAnimPart::~CheckAnimPart() = default;

void CheckAnimPart::init(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;
    if (mLayout->GetAnimResourceData(sCheckAnim.cstr()))
        mAnimator = mLayout->createAnimatorAuto(sCheckAnim.cstr(), false);
}

void CheckAnimPart::startOpenAnim(bool animate) {
    if (!mLayout)
        return;

    if (animate) {
        if (mLayout->mAnimState == 0 || mLayout->mAnimState == 3)
            mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(0), true);
    } else if (mLayout->mAnimState != 2) {
        mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
    }
}

void CheckAnimPart::startCloseAnim(bool animate) {
    if (!mLayout)
        return;

    if (animate) {
        if (isOpen())
            mLayout->startAnimCloseImpl_(false, false);
    } else if (mLayout->mAnimState != 0) {
        mLayout->startAnimCloseImpl_(false, true);
    }
}

bool CheckAnimPart::isOpen() const {
    return mLayout && (mLayout->mAnimState == 1 || mLayout->mAnimState == 2);
}

// NON_MATCHING: the compiler gives the null pane and null layout separate false returns
// instead of sharing one return with a preloaded result.
bool CheckAnimPart::isRootPaneChildOf(const nn::ui2d::Pane* pane) const {
    if (!pane || !mLayout)
        return false;
    return mLayout->GetPane()->GetParent() == pane;
}

void CheckAnimPart::setCheckAnim(bool checked, bool animate) {
    if (!mAnimator)
        return;

    if (checked) {
        if (animate)
            mAnimator->PlayAuto(-1.0f);
        else
            mAnimator->StopAtMin();
    } else {
        if (animate)
            mAnimator->PlayAuto(1.0f);
        else
            mAnimator->StopAtMax();
    }
}

}  // namespace uking::ui
