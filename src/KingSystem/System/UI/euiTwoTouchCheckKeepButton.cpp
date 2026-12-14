#include "KingSystem/System/UI/euiTwoTouchCheckKeepButton.h"

#include <basis/seadNew.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_ControlSrc.h"

namespace eui {

const char* TwoTouchCheckKeepButton::getClassName() const {
    return "TwoTouchCheckKeepButton";
}

TwoTouchCheckKeepButton::TwoTouchCheckKeepButton() {}

TwoTouchCheckKeepButton::TwoTouchCheckKeepButton(const TwoTouchCheckKeepButton& other,
                                                 LayoutEx* layout, sead::Heap* heap)
    : CheckKeepButton(other, layout, heap) {
    mAnimatorSetTwoTouch = new (heap) AnimatorSet(*other.mAnimatorSetTwoTouch, layout, heap);
    mAnimatorSetTwoTouch->SetSkipFirstFrameAll(true);
    mAnimatorSetTwoTouch->SetSoundLinkAll(false);

    Animator* current = mAnimatorSetTwoTouch->getCurrent();
    current->nn::ui2d::AnimTransform::SetEnabled(false);
    current->mRate = 0.0f;

    mAnimatorSetDefault = mAnimatorSet;
}

// NON_MATCHING: the empty base destructor is defined out of line, so this destructor calls it
// instead of reaching the shared ControlBase destructor directly; the behaviour is identical.
TwoTouchCheckKeepButton::~TwoTouchCheckKeepButton() = default;

bool TwoTouchCheckKeepButton::HitTest(const sead::Vector2f& pos) const {
    if (mState == State::Cancel)
        return false;

    return AnimButton::HitTest(pos);
}

void TwoTouchCheckKeepButton::ActivateByBoxCursor() {
    if (mFlags & Flag_OnOffState) {
        mAnimatorSet = mAnimatorSetDefault;
        mTwoTouchActive = false;
    }

    AnimButton::ActivateByBoxCursor();
}

void TwoTouchCheckKeepButton::InactivateByBoxCursor() {
    AnimButton::InactivateByBoxCursor();

    if (!(mFlags & Flag_OnOffState))
        return;
    if (!mChecked)
        return;
    if (mState == State::DownStart)
        ForceOff();
}

void TwoTouchCheckKeepButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::BuildStateAnim(src, layout);

    const char* names[8];
    names[0] = src.FindFunctionalAnimName("TouchOn2");
    names[1] = src.FindFunctionalAnimName("");
    names[2] = src.FindFunctionalAnimName("TouchOff2");
    names[3] = src.FindFunctionalAnimName("");
    names[4] = src.FindFunctionalAnimName("TouchDecide2");
    names[5] = src.FindFunctionalAnimName("");
    names[6] = src.FindFunctionalAnimName("TouchCancel");
    names[7] = src.FindFunctionalAnimName("");

    mAnimatorSetTwoTouch = layout->createAnimatorSet(names, 8, true);
    mAnimatorSetTwoTouch->SetSkipFirstFrameAll(true);
    mAnimatorSetTwoTouch->SetSoundLinkAll(false);

    Animator* current = mAnimatorSetTwoTouch->getCurrent();
    current->nn::ui2d::AnimTransform::SetEnabled(false);
    current->mRate = 0.0f;

    mAnimatorSetDefault = mAnimatorSet;
}

// NON_MATCHING: the compiler folds the equivalent cancel and off state comparisons into a single
// comparison; the operations and results are identical.
bool TwoTouchCheckKeepButton::ProcessCancel() {
    if ((mFlags & Flag_OnOffState) && mTwoTouchActive) {
        switch (mState) {
        case State::OnStart:
        case State::OffStart:
        case State::On:
        case State::DownStart:
        case State::Down:
            return false;
        case State::Cancel:
            return true;
        case State::Off:
            StartCancel();
            ChangeState(State::Cancel);
            return true;
        }
        return true;
    }

    return AnimButton::ProcessCancel();
}

void TwoTouchCheckKeepButton::StartDown() {
    if ((mFlags & Flag_OnOffState) && !mTwoTouchActive)
        AnimButton::StartDown();
    else
        CheckKeepButton::StartDown();
}

bool TwoTouchCheckKeepButton::UpdateDown() {
    if ((mFlags & Flag_OnOffState) && !mTwoTouchActive)
        return AnimButton::UpdateDown();

    return CheckButton::UpdateDown();
}

void TwoTouchCheckKeepButton::FinishDown() {
    if ((mFlags & Flag_OnOffState) && !mTwoTouchActive) {
        mAnimatorSet = mAnimatorSetTwoTouch;
        mTwoTouchActive = true;
    }

    AnimButton::FinishDown();
}

void TwoTouchCheckKeepButton::StartCancel() {
    mAnimatorSet->select(6)->Play(Animator::Once, 1.0f);
}

bool TwoTouchCheckKeepButton::UpdateCancel() {
    return (mAnimatorSet->getCurrent()->mFlags & Animator::Flag_Finished) != 0;
}

void TwoTouchCheckKeepButton::FinishCancel() {
    mAnimatorSet = mAnimatorSetDefault;
    mTwoTouchActive = false;

    AnimButton::SelectStateAnim(0)->StopAtMin();
    ChangeState(State::Off);
}

}  // namespace eui
