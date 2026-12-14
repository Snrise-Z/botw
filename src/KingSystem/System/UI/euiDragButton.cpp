#include "KingSystem/System/UI/euiDragButton.h"

#include <nn/ui2d/ui2d_Layout.h>
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace eui {

DragButton::DragButton()
    : mPane(nullptr), mDragStartPos(0.0f, 0.0f), mDragStartPanePos(0.0f, 0.0f), mDragX(true),
      mDragY(true) {
    mFlags |= Flag_DragButton;
}

DragButton::~DragButton() = default;

const char* DragButton::getClassName() const {
    return "DragButton";
}

void DragButton::Build(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    AnimButton::Build(src, layout);

    mFlags &= ~Flag_AnimButton;
    mPane = layout->GetPane();
}

void DragButton::StartDrag(const sead::Vector2f& pos) {
    mDragStartPos = pos;

    nn::ui2d::Pane* pane = mPane;
    mDragStartPanePos = sead::Vector2f(pane->GetPosition().x, pane->GetPosition().y);
}

void DragButton::UpdateDrag(const sead::Vector2f* pos) {
    if (!pos)
        return;

    f32 x = mDragStartPanePos.x;
    if (mDragX)
        x += pos->x - mDragStartPos.x;

    f32 y = mDragStartPanePos.y;
    if (mDragY)
        y += pos->y - mDragStartPos.y;

    nn::ui2d::Pane* pane = mPane;
    nn::util::Float3 pane_pos = pane->GetPosition();
    pane_pos.x = x;
    pane_pos.y = y;
    pane->SetPosition(pane_pos);
}

void DragButton::FinishDrag(const sead::Vector2f* pos) {
    if (mFlags & Flag_OnOffState)
        Off();
    else
        Cancel();
}

void DragButton::BuildStateAnim(const nn::ui2d::ControlSrc& src, LayoutEx* layout) {
    const char* names[8];
    names[0] = src.FindFunctionalAnimName("On");
    names[1] = src.FindFunctionalAnimName("TouchOn");
    names[2] = src.FindFunctionalAnimName("Off");
    names[3] = src.FindFunctionalAnimName("TouchOff");
    names[4] = src.FindFunctionalAnimName("Decide");
    names[5] = src.FindFunctionalAnimName("TouchDecide");
    names[6] = src.FindFunctionalAnimName("Cancel");
    names[7] = src.FindFunctionalAnimName("TouchCancel");

    mAnimatorSet = layout->createAnimatorSet(names, 8, true);
}

void DragButton::StartCancel() {
    SelectStateAnim(6)->Play(Animator::Once, 1.0f);
}

void DragButton::FinishCancel() {
    const u16 flags = mFlags;
    Animator* animator = SelectStateAnim(0);

    if (flags & Flag_OnOffState) {
        animator->StopAtMin();
        ChangeState(State::Off);
    } else {
        animator->StopAtMax();
        ChangeState(State::On);
    }
}

}  // namespace eui
