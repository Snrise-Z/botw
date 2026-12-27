#pragma once

#include "Game/UI/uiGuideStatePart.h"
#include "Game/UI/uiSlideObject.h"

namespace nn::ui2d {
class Pane;
}

namespace uking::ui {

/// The D-pad shortcut menu's scrolling row of items.
class ShortCutList : public SlideObject {
public:
    NN_RUNTIME_TYPEINFO(SlideObject)

    ShortCutList();
    ~ShortCutList() override;

    void initGuideStatePart(eui::LayoutEx* layout);
    f32 findNeighbourBombLoopAnimFrameMaybe(s32 index);
    f32 findNeighbourIconNowAnimFrameMaybe(s32 index);
    eui::LayoutEx* findOpenEffectLayoutNearIndex(s32 index, s32 effect);

    void onPostUpdate() override;

private:
    template <typename GetFrame>
    f32 findNeighbourAnimFrame(s32 index, GetFrame get_frame);

    nn::ui2d::Pane* mFocusPane;   // 0x3c8
    sead::Vector2f mFocusOrigin;  // 0x3d0
    f32 mTargetFocusX;            // 0x3d8
    GuideStatePart mGuideState;   // 0x3e0
};
KSYS_CHECK_SIZE_NX150(ShortCutList, 0x410);

}  // namespace uking::ui
