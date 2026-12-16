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
#include "KingSystem/System/UI/ui2dDynamicCastMaybe.h"
#include "KingSystem/System/UI/ui2dTextBox.h"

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

}  // namespace uking::ui
