#include "Game/UI/uiShopInfoSubTextPart.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiGrammar.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

ShopInfoSubTextPart::ShopInfoSubTextPart(eui::LayoutEx* owner)
    : PartBase(owner), mStateAnimator(nullptr) {}

ShopInfoSubTextPart::~ShopInfoSubTextPart() = default;

void ShopInfoSubTextPart::init() {
    mStateAnimator = mLayout->createAnimatorAuto("State", true);
}

void ShopInfoSubTextPart::setNumTextAndState(s32 number, u32 state) {
    sead::FixedStringBuilder<32> builder;
    eui::Grammar::formatNumberWithDelimiter(&builder, number);
    setWidgetString(mLayout, "T_Num_00", builder);
    if (mStateAnimator)
        mStateAnimator->Stop(static_cast<f32>(state));
}

void ShopInfoSubTextPart::setStateFrame2() {
    if (mStateAnimator)
        mStateAnimator->Stop(2.0f);
}

}  // namespace uking::ui
