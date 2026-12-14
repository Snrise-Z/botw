#include "KingSystem/System/UI/euiUniteButton.h"

#include <math/seadVector.h>
#include <prim/seadSafeString.hpp>
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "nn/ui2d/ui2d_Pane.h"
#include "nn/ui2d/ui2d_ResExtUserData.h"

namespace eui {

// NON_MATCHING: the constructor stores the vtable pointer after the member stores rather than
// between them; the stores themselves are identical.
UniteButton::UniteButton() {
    mDragStartPos = sead::Vector2f(0.0f, 0.0f);
    mDragStartPanePos = sead::Vector2f(0.0f, 0.0f);
    mButtonType = ButtonType::NormalButton;
    mChecked = false;
    mDragX = true;
    mDragY = true;
    mAnimatorCheck = nullptr;
    mAnimatorDrag = nullptr;
}

// NON_MATCHING: the drag position vectors are copied element by element instead of as one
// 64-bit block, and the inlined SetButtonType allocates its registers differently.
UniteButton::UniteButton(const UniteButton& other, LayoutEx* layout, sead::Heap* heap)
    : AnimButton() {
    mAnimatorCheck = nullptr;
    mAnimatorDrag = nullptr;
    mDragStartPos = other.mDragStartPos;
    mDragStartPanePos = other.mDragStartPanePos;
    mButtonType = ButtonType::NormalButton;
    mChecked = false;
    mDragX = other.mDragX;
    mDragY = other.mDragY;

    AnimButton::CloneImpl_(other, layout, heap);
    SetButtonType(other.mButtonType);

    if (other.mAnimatorCheck) {
        mAnimatorCheck =
            layout->tryCreateAnimatorAutoWithWarning(other.mAnimatorCheck->mTagName, true);
        if (mAnimatorCheck) {
            mAnimatorCheck->mFlags |= Animator::Flag_SkipFirstFrame;
            mAnimatorCheck->mFlags &= ~Animator::Flag_SoundLink;
        }
    }

    if (other.mAnimatorDrag) {
        mAnimatorDrag =
            layout->tryCreateAnimatorAutoWithWarning(other.mAnimatorDrag->mTagName, true);
        if (mAnimatorDrag) {
            mAnimatorDrag->mFlags |= Animator::Flag_SkipFirstFrame;
            mAnimatorDrag->mFlags &= ~Animator::Flag_SoundLink;
        }
    }
}

UniteButton::~UniteButton() = default;

const char* UniteButton::getClassName() const {
    return "UniteButton";
}

// NON_MATCHING: the button type parameter is re-read from the stack with a different register
// allocation than the original; the flag updates and stores are identical.
void UniteButton::SetButtonType(ButtonType type) {
    u16 flags = mFlags;

    if (type == ButtonType::DecisionButton)
        flags |= Flag_DecisionButton;
    else
        flags &= ~Flag_DecisionButton;

    if (type == ButtonType::DragButton)
        flags |= Flag_DragButton;
    else
        flags &= ~Flag_DragButton;

    mButtonType = type;
    mFlags = flags;
}

// NON_MATCHING: the register allocation and stack frame of the string comparison differ from
// the original; the operations are identical.
void UniteButton::Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::Build(src, layout);

    const nn::ui2d::ResExtUserData* data =
        layout->GetPane()->FindExtUserDataByName("UniteButtonType");
    if (!data)
        data = src.FindExtUserDataByName("UniteButtonType");

    if (data) {
        const char* type_name = data->getData();
        for (ButtonType::iterator it = ButtonType::begin(); it != ButtonType::end(); ++it) {
            if (sead::SafeString(type_name).isEqual((*it).text())) {
                SetButtonType(*it);
                break;
            }
        }
    }

    const char* check_anim = src.FindFunctionalAnimName("Check");
    if (check_anim && check_anim[0]) {
        mAnimatorCheck = layout->tryCreateAnimatorAutoWithWarning(check_anim, true);
        if (mAnimatorCheck) {
            mAnimatorCheck->mFlags |= Animator::Flag_SkipFirstFrame;
            mAnimatorCheck->mFlags &= ~Animator::Flag_SoundLink;
        }
    }

    const char* drag_anim = src.FindFunctionalAnimName("DragOnOff");
    if (drag_anim && drag_anim[0]) {
        mAnimatorDrag = layout->tryCreateAnimatorAutoWithWarning(drag_anim, true);
        if (mAnimatorDrag) {
            mAnimatorDrag->mFlags |= Animator::Flag_SkipFirstFrame;
            mAnimatorDrag->mFlags &= ~Animator::Flag_SoundLink;
        }
    }
}

void UniteButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    const char* names[8];
    names[0] = src.FindFunctionalAnimName("Select");
    names[1] = src.FindFunctionalAnimName("TouchSelect");
    names[2] = src.FindFunctionalAnimName("UnSelect");
    names[3] = src.FindFunctionalAnimName("TouchUnSelect");
    names[4] = src.FindFunctionalAnimName("Decide");
    names[5] = src.FindFunctionalAnimName("TouchDecide");
    names[6] = src.FindFunctionalAnimName("Cancel");
    names[7] = src.FindFunctionalAnimName("TouchCancel");

    mAnimatorSet = layout->createAnimatorSet(names, 8, true);
}

void UniteButton::Uncheck() {
    if (mButtonType > ButtonType::CheckKeepButton)
        return;

    if (!mChecked)
        return;

    if (IsPlayDisableAnim())
        return;

    if (mAnimatorCheck)
        mAnimatorCheck->Play(Animator::Once, -1.0f);

    mChecked = false;
}

void UniteButton::ForceSetChecked(bool checked) {
    mChecked = checked;

    if (!mAnimatorCheck)
        return;

    if (checked)
        mAnimatorCheck->StopAtMax();
    else
        mAnimatorCheck->StopAtMin();
}

void UniteButton::StartDrag(const sead::Vector2f& pos) {
    nn::ui2d::Pane* pane = mLayout->GetPane();

    mDragStartPos = pos;
    mDragStartPanePos = sead::Vector2f(pane->GetPosition().x, pane->GetPosition().y);

    if (mAnimatorDrag)
        mAnimatorDrag->Play(Animator::Once, 1.0f);
}

// NON_MATCHING: the pane lookup is scheduled after the first delta computation instead of
// before it; the operations are identical.
void UniteButton::UpdateDrag(const sead::Vector2f* pos) {
    if (!pos)
        return;

    f32 x = mDragStartPanePos.x;
    if (mDragX)
        x += pos->x - mDragStartPos.x;

    f32 y = mDragStartPanePos.y;
    if (mDragY)
        y += pos->y - mDragStartPos.y;

    nn::ui2d::Pane* pane = mLayout->GetPane();
    nn::util::Float3 pane_pos = pane->GetPosition();
    pane_pos.x = x;
    pane_pos.y = y;
    pane->SetPosition(pane_pos);
}

void UniteButton::FinishDrag(const sead::Vector2f* pos) {
    if (mFlags & Flag_OnOffState)
        Off();
    else
        Cancel();

    if (mAnimatorDrag)
        mAnimatorDrag->PlayFromCurrent(Animator::Once, -1.0f);
}

bool UniteButton::HitTest(const sead::Vector2f& pos) const {
    if ((mButtonType == ButtonType::SelectButton || mButtonType == ButtonType::DragButton) &&
        mState == State::Cancel)
        return false;

    return AnimButton::HitTest(pos);
}

void UniteButton::StartOn() {
    AnimButton::StartOn();
}

void UniteButton::StartDown() {
    AnimButton::StartDown();

    if (mButtonType == ButtonType::CheckButton ||
        (mButtonType == ButtonType::CheckKeepButton && !mChecked)) {
        if (IsPlayDisableAnim())
            return;

        if (mAnimatorCheck)
            mAnimatorCheck->Play(Animator::Once, mChecked ? -1.0f : 1.0f);

        mChecked = !mChecked;
    }
}

bool UniteButton::UpdateDown() {
    const bool done = AnimButton::UpdateDown();

    if (mButtonType > ButtonType::CheckKeepButton)
        return done;

    if (mChecked) {
        Animator* animator = mAnimatorCheck;
        return done && animator->mFrame == static_cast<f32>(animator->GetFrameSize());
    }

    return done && mAnimatorCheck->mFrame == 0.0f;
}

void UniteButton::FinishDown() {
    if (mButtonType == ButtonType::SelectButton || mButtonType == ButtonType::DragButton)
        ChangeState(State::Down);
    else if (mButtonType == ButtonType::DecisionButton)
        ChangeState(State::Down);
    else
        AnimButton::FinishDown();
}

void UniteButton::StartCancel() {
    if (mButtonType == ButtonType::SelectButton || mButtonType == ButtonType::DragButton) {
        if (mAnimatorSet->getAnimator(6) || mAnimatorSet->getAnimator(7)) {
            Animator* animator = SelectStateAnim(6);
            animator->Play(Animator::Once, 1.0f);
        }
    } else {
        ButtonBase::StartCancel();
    }
}

bool UniteButton::UpdateCancel() {
    if (mButtonType == ButtonType::SelectButton || mButtonType == ButtonType::DragButton) {
        if (mAnimatorSet->getAnimator(6) || mAnimatorSet->getAnimator(7))
            return (mAnimatorSet->getCurrent()->mFlags & 1) != 0;

        return true;
    }

    return ButtonBase::UpdateCancel();
}

void UniteButton::FinishCancel() {
    if (mButtonType == ButtonType::SelectButton || mButtonType == ButtonType::DragButton) {
        SelectStateAnim(0)->StopAtMin();
        ChangeState(State::Off);
        return;
    }

    ButtonBase::FinishCancel();
}

bool UniteButton::ProcessOn() {
    if (mButtonType == ButtonType::DecisionButton) {
        if (mState == State::DownStart || mState == State::Down)
            return true;
    } else if (mButtonType == ButtonType::SelectButton || mButtonType == ButtonType::DragButton) {
        if (mState == State::Down)
            return true;
    }

    return AnimButton::ProcessOn();
}

bool UniteButton::ProcessOff() {
    if ((mButtonType == ButtonType::DecisionButton || mButtonType == ButtonType::DragButton ||
         mButtonType == ButtonType::SelectButton) &&
        (mState == State::DownStart || mState == State::Down))
        return true;

    return AnimButton::ProcessOff();
}

// NON_MATCHING: the two state comparisons are emitted in the opposite order and the return for
// the untouched state is placed in a different block; the operations are identical.
bool UniteButton::ProcessCancel() {
    if (mButtonType == ButtonType::SelectButton || mButtonType == ButtonType::DragButton) {
        if (mState == State::DownStart)
            return false;

        if (mState == State::Down) {
            StartCancel();
            ChangeState(State::Cancel);
        }
    }

    return true;
}

}  // namespace eui
