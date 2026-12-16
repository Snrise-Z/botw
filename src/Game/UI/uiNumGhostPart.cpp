#include "Game/UI/uiNumGhostPart.h"

#include <cfloat>
#include <math/seadMathCalcCommon.h>
#include <prim/seadSafeString.h>
#include <prim/seadStringBuilder.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiGrammar.h"
#include "KingSystem/System/UI/euiLayoutEx.h"
#include "KingSystem/System/UI/euiTextBoxEx.h"
#include "KingSystem/System/UI/ui2dTextBox.h"
#include "nn/ui2d/ui2d_DynamicCast.h"

extern template eui::TextBoxEx*
nn::ui2d::DynamicCast<eui::TextBoxEx*, nn::ui2d::Pane>(nn::ui2d::Pane*);

namespace uking::ui {

NumGhostPart::NumGhostPart() {}

NumGhostPart::~NumGhostPart() {}

void NumGhostPart::init(eui::LayoutEx* layout, nn::ui2d::TextBox* countTextBox) {
    if (!layout)
        return;

    mLayout = layout;
    mCountTextBox = countTextBox;

    nn::ui2d::Pane* pane = layout->GetPane()->FindPaneByName("T_RupeeGhost_00", true);
    mGhostTextBox = nn::ui2d::DynamicCast<eui::TextBoxEx*>(pane);

    mGhostInAnim = mLayout->tryCreateAnimatorAuto("GhostIn", false);
    if (mGhostInAnim)
        mGhostInAnim->StopAtMin();

    mPlusMinusAnim = mLayout->tryCreateAnimatorAuto("PlusMinus", false);
}

void NumGhostPart::setFlashAnimator(eui::Animator* anim) {
    mFlashAnimator = anim;
}

void NumGhostPart::setCountDiff(s32 countDiff) {
    mCountDiff = countDiff;
}

// NON_MATCHING: codegen only: the zero-initialisation of the stack string builder and the sign
// extension of the count difference are scheduled differently, and the final position delta adds
// its operands in the opposite order. The computed values are identical.
void NumGhostPart::update() {
    if (!mLayout)
        return;

    if (!mGhostInAnim)
        return;

    if (mCountDiff != 0) {
        sead::FixedStringBuilder<32> text;
        eui::Grammar::formatNumberWithDelimiter(&text, sead::Mathi::abs(mCountDiff));
        setWidgetString(mLayout, "T_RupeeGhost_00", text);

        mGhostInAnim->PlayAuto(1.0f);
        if (mFlashAnimator)
            mFlashAnimator->PlayAuto(1.0f);

        mIsPlus = mCountDiff > 0;
        if (mPlusMinusAnim)
            mPlusMinusAnim->Stop(mIsPlus ? 0.0f : 1.0f);

        mCountDiff = 0;
    }

    if (!mCountTextBox)
        return;

    if (mGhostInAnim->mRate == 0.0f)
        return;

    const nn::ui2d::Rect countRect = mCountTextBox->GetTextDrawRect();
    const f32 countRight = mCountTextBox->GetPosition().x + (countRect.right - countRect.left);

    const nn::ui2d::Rect ghostRect = mGhostTextBox->GetTextDrawRect();
    nn::ui2d::Pane* pane = mLayout->GetPane();
    const f32 ghostRight =
        pane->GetPosition().x + mGhostTextBox->GetPosition().x + (ghostRect.right - ghostRect.left);

    const f32 diff = countRight - ghostRight;
    if (diff > FLT_EPSILON || diff < -FLT_EPSILON) {
        nn::util::Float3 pos = pane->GetPosition();
        pos.x += diff;
        pane->SetPosition(pos);
    }
}

}  // namespace uking::ui
