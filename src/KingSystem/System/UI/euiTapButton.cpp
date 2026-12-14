#include "KingSystem/System/UI/euiTapButton.h"

#include <basis/seadNew.h>
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiAnimatorSet.h"
#include "KingSystem/System/UI/euiBoundingEx.h"
#include "KingSystem/System/UI/euiButtonGroup.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiNwAllocator.h"
#include "KingSystem/System/UI/euiScreen.h"
#include "nn/font/nnFontUtil.h"
#include "nn/ui2d/ui2d_Pane.h"
#include "nn/ui2d/ui2d_ResExtUserData.h"

namespace eui {

const char* TapButton::getClassName() const {
    return "TapButton";
}

TapButton::~TapButton() = default;

void TapButton::On() {}

void TapButton::Off() {}

// NON_MATCHING: clang lowers the switch to bit tests instead of the original jump table; the
// dispatched transitions are identical.
bool TapButton::ProcessDown() {
    switch (mState) {
    case State::DownStart:
    case State::Down:
        return true;
    case State::Off:
        StartDown();
        ChangeState(State::DownStart);
        return false;
    default:
        return false;
    }
}

void TapButton::FinishDown() {
    ChangeState(State::Down);
    ChangeState(State::Off);
}

void TapButton::ForceOff() {
    ButtonBase::ForceOff();
    SelectStateAnim(4)->StopAtMin();
}

void TapButton::CreateTapButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group) {
    if (!nn::font::IsDerivedFrom<BoundingEx, nn::ui2d::Pane>(pane))
        return;

    const nn::ui2d::ResExtUserData* data = pane->FindExtUserDataByName("TapButtonAnim");
    if (!data)
        return;

    Animator* animator = layout->tryCreateAnimatorAuto(data->getData(), true);
    if (!animator)
        return;

    sead::Heap* heap = GetNwAllocatorHeap();
    TapButton* button = new (heap) TapButton;

    button->mLayout = layout;
    const Screen* screen = layout->mScreen;
    button->SetTouch(screen != nullptr && screen->isButtonUpdateEnabled());

    button->mPane = pane;
    button->mAnimatorSet = new (heap) AnimatorSet();
    button->mAnimatorSet->allocBuffer(6, heap);

    animator->mFlags &= ~(Animator::Flag_SkipFirstFrame | Animator::Flag_SoundLink);
    animator->mFlags |= Animator::Flag_SkipFirstFrame;

    button->mAnimatorSet->setAnimator(4, animator);

    button->mName = pane->GetName();
    button->mFlags |= Flag_DownWithTouchOn;

    group->AddButton(*button);
}

}  // namespace eui
