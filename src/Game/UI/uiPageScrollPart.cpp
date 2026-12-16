#include "Game/UI/uiPageScrollPart.h"

#include <math/seadMathCalcCommon.h>

#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

PageScrollPart::~PageScrollPart() {}

void PageScrollPart::init(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;

    mPageNumAnim = layout->createAnimatorAuto("PageNum", false);
    if (mPageNumAnim)
        mPageNumStep = static_cast<f32>(mPageNumAnim->GetFrameSize()) / 20.0f;

    mScrollAnim = layout->createAnimatorAuto("Scroll", false);
    if (mScrollAnim)
        mScrollStep = static_cast<f32>(mScrollAnim->GetFrameSize()) / 20.0f;
}

// NON_MATCHING: codegen only: the compiler restated the lower-bound clamp with the opposite
// comparison; the clamped page number is the same.
void PageScrollPart::setPage(s32 pageCount) {
    if (!mPageNumAnim)
        return;

    if (pageCount > 20)
        pageCount = 20;
    if (pageCount < 0)
        pageCount = 0;

    mPageNumAnim->Stop(static_cast<f32>(pageCount) * mPageNumStep);
    mPageCount = pageCount;
}

}  // namespace uking::ui
