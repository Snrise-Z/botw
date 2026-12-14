#include "KingSystem/System/UI/euiHoverButton.h"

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

const char* HoverButton::getClassName() const {
    return "HoverButton";
}

void HoverButton::Down() {
    if (mFlags & Flag_OnOffState)
        Off();
}

void HoverButton::Initialize(sead::Heap* heap, nn::ui2d::Pane* pane, Animator* animator,
                             LayoutEx* layout) {
    mLayout = layout;

    const Screen* screen = layout->mScreen;
    AnimButton::SetTouch(screen != nullptr && screen->isButtonUpdateEnabled());

    mFlags &= ~Flag_AnimButton;
    mPane = pane;

    mAnimatorSet = new (heap) AnimatorSet();
    mAnimatorSet->allocBuffer(4, heap);

    animator->mFlags &= ~(Animator::Flag_SkipFirstFrame | Animator::Flag_SoundLink);
    animator->mFlags |= Animator::Flag_SkipFirstFrame;

    mAnimatorSet->setAnimator(0, animator);

    mPaneData = reinterpret_cast<void*>(reinterpret_cast<u8*>(pane) + 0xb8);
    mFlags |= Flag_NoTrigTouchOn;
}

void HoverButton::CreateHoverButton(nn::ui2d::Pane* pane, LayoutEx* layout, ButtonGroup* group) {
    if (!nn::font::IsDerivedFrom<BoundingEx, nn::ui2d::Pane>(pane))
        return;

    const nn::ui2d::ResExtUserData* data = pane->FindExtUserDataByName("HoverButtonAnim");
    if (!data)
        return;

    Animator* animator = layout->tryCreateAnimatorAuto(data->getData(), true);
    if (!animator)
        return;

    sead::Heap* heap = GetNwAllocatorHeap();
    HoverButton* button = new (heap) HoverButton;
    button->Initialize(heap, pane, animator, layout);
    group->mButtons.push_back(*button);
}

}  // namespace eui
