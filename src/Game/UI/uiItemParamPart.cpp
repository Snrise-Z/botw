#include "Game/UI/uiItemParamPart.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

ItemParamPart::ItemParamPart() {}

ItemParamPart::~ItemParamPart() {}

void ItemParamPart::init(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;
    mCategoryAnim = mLayout->createAnimatorAuto("Category", false);
    mHeartMarkOffAnim = mLayout->createAnimatorAuto("HeartMarkOff", true);
    mNumberAnim = mLayout->createAnimatorAuto("Number", true);
}

void ItemParamPart::setValue(s32 value, s32 number, s32 mode) {
    if (mLayout) {
        if (value == -1) {
            mLayout->startAnimCloseImpl_(false, true);
            return;
        }

        mLayout->startAnimOpenImpl_(false, static_cast<eui::LayoutEx::OpenAnim>(1), true);
        if (mCategoryAnim)
            mCategoryAnim->Stop(static_cast<f32>(value));
    }

    if (static_cast<u32>(value) <= 3) {
        setNumberText(number);
        if (mNumberAnim) {
            if (mode < 2) {
                mNumberAnim->StopAtMin();
            } else {
                f32 frame;
                switch (mode) {
                case 2:
                    frame = 1.0f;
                    break;
                case 3:
                    frame = 2.0f;
                    break;
                case 4:
                    frame = 0.0f;
                    break;
                case 5:
                    frame = 3.0f;
                    break;
                default:
                    frame = 0.0f;
                    break;
                }
                mNumberAnim->Stop(frame);
            }
        }
    } else if ((value | 1) == 5) {
        if (mHeartMarkOffAnim) {
            if (number <= 0)
                mHeartMarkOffAnim->StopAtMax();
            else
                mHeartMarkOffAnim->StopAtMin();
        }
    }
}

void ItemParamPart::setNumberText(s32 number) {
    if (!mLayout)
        return;

    sead::FixedSafeString<32> text;
    text.format("%d", number);

    sead::FixedSafeString<32> specialText;
    if (formatSpecialAttackPower(number, &specialText))
        text.copy(specialText);

    setWidgetString(mLayout, "T_Num_00", text);
}

}  // namespace uking::ui
