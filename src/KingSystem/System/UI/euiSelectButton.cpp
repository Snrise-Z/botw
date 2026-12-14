#include "KingSystem/System/UI/euiSelectButton.h"

#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiAnimatorSet.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_ControlSrc.h"

namespace eui {

const char* SelectButton::getClassName() const {
    return "SelectButton";
}

SelectButton::SelectButton(const SelectButton& other, LayoutEx* layout, sead::Heap* heap)
    : AnimButton() {
    AnimButton::CloneImpl_(other, layout, heap);
}

void SelectButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    const char* names[7];
    names[0] = src.FindFunctionalAnimName("On");
    names[1] = src.FindFunctionalAnimName("TouchOn");
    names[2] = src.FindFunctionalAnimName("Off");
    names[3] = src.FindFunctionalAnimName("TouchOff");
    names[4] = src.FindFunctionalAnimName("Decide");
    names[5] = src.FindFunctionalAnimName("TouchDecide");
    names[6] = src.FindFunctionalAnimName("Cancel");

    mAnimatorSet = layout->createAnimatorSet(names, 7, true);
}

bool SelectButton::HitTest(const sead::Vector2f& pos) const {
    if (mState == State::Cancel)
        return false;

    return AnimButton::HitTest(pos);
}

bool SelectButton::ProcessOn() {
    bool result = true;

    switch (mState) {
    case State::Off:
    case State::OffStart:
        StartOn();
        ChangeState(State::OnStart);
        break;
    case State::DownStart:
    case State::Cancel:
        result = false;
        break;
    }

    return result;
}

// NON_MATCHING: the compiler folds the two state comparisons into a single bit test instead of
// emitting the two separate comparisons of the original; the transition is identical.
bool SelectButton::ProcessOff() {
    if (mState == State::On || mState == State::OnStart) {
        StartOff();
        ChangeState(State::OffStart);
    }

    return true;
}

void SelectButton::StartCancel() {
    mAnimatorSet->select(6)->Play(Animator::Once, 1.0f);
}

bool SelectButton::UpdateCancel() {
    return (mAnimatorSet->getCurrent()->mFlags & Animator::Flag_Finished) != 0;
}

// NON_MATCHING: the compiler lays the down branch out in line and jumps to the state check,
// while the original keeps the state check in line; the transitions are identical.
bool SelectButton::ProcessCancel() {
    if (mState == State::Down) {
        StartCancel();
        ChangeState(State::Cancel);
        return true;
    }

    return mState != State::DownStart;
}

void SelectButton::FinishDown() {
    ChangeState(State::Down);
}

void SelectButton::FinishCancel() {
    SelectStateAnim(0)->StopAtMin();
    ChangeState(State::Off);
}

}  // namespace eui
