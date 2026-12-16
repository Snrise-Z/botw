#include "Game/UI/uiPaneSlideItemMaybe.h"

#include <nn/ui2d/ui2d_Pane.h>

#include "Game/UI/uiPaneSlideGroupMaybe.h"

namespace uking::ui {

PaneSlideItemMaybe::PaneSlideItemMaybe()
    : mGroup(nullptr), mPane(nullptr), mBaseTranslate(sead::Vector2f::zero),
      mTranslate(sead::Vector2f::zero) {}

PaneSlideItemMaybe::~PaneSlideItemMaybe() = default;

void PaneSlideItemMaybe::setPaneTranslateWithOffset(const sead::Vector2f& pos,
                                                    const sead::Vector2f& offset) {
    mTranslate = mBaseTranslate;
    mTranslate.set(pos.x + offset.x + mBaseTranslate.x, pos.y + offset.y + mBaseTranslate.y);

    if (mPane)
        mPane->SetPosition(nn::util::Float3{mTranslate.x, mTranslate.y, 0.0f});
}

void PaneSlideItemMaybe::clampSlideTarget(bool reset) {
    PaneSlideGroupMaybe* group = mGroup;
    if (!group)
        return;

    f32 offset;
    f32 lower;
    f32 upper;
    switch (group->mDir) {
    case 0:
        offset = mBaseTranslate.y + group->mSlideTarget;
        lower = 0.0f;
        upper = group->mRect.w - group->mRect.y;
        break;
    case 1:
        offset = mBaseTranslate.y + group->mSlideTarget;
        lower = -(group->mRect.w - group->mRect.y);
        upper = 0.0f;
        break;
    case 2:
        offset = mBaseTranslate.x + group->mSlideTarget;
        lower = -(group->mRect.z - group->mRect.x);
        upper = 0.0f;
        break;
    case 3:
        offset = mBaseTranslate.x + group->mSlideTarget;
        lower = 0.0f;
        upper = group->mRect.z - group->mRect.x;
        break;
    default:
        offset = 0.0f;
        lower = 0.0f;
        upper = 0.0f;
        break;
    }

    f32 delta = offset < lower ? offset - lower : 0.0f;
    delta = upper < offset ? offset - upper : delta;
    group->mSlideTarget -= delta;

    if (reset) {
        group->mSlide = group->mSlideTarget;
        group->mSpring.set(0.0f, 0.0f);
        group->mSpringStepFunc = nullptr;
    }
}

}  // namespace uking::ui
