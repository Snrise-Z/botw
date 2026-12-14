#include "Game/UI/uiNumberPart.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

NumberPart::NumberPart() {}

NumberPart::~NumberPart() {}

void NumberPart::initAnimators(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;
    mTexPatternAnim = mLayout->createAnimatorAuto("TexPattern", false);
    mColorAnim = mLayout->createAnimatorAuto("Color", false);
    mNumberAnim = mLayout->createAnimatorAuto("Number", false);
    mNumberOldAnim = mLayout->createAnimatorAuto("NumberOld", false);
}

void NumberPart::setValue(u32 value, s32 number, s32 mode) {
    if (!mLayout)
        return;

    if (mTexPatternAnim)
        mTexPatternAnim->Stop(static_cast<f32>(value));
    if (mColorAnim)
        mColorAnim->StopAtMin();

    setText(number, 1);

    if (mNumberOldAnim) {
        if (mode < 2) {
            mNumberOldAnim->StopAtMin();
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
            mNumberOldAnim->Stop(frame);
        }
    }
}

void NumberPart::setText(s32 number, bool mode) {
    sead::FixedSafeString<32> text;
    text.format("%d", number);

    sead::FixedSafeString<32> specialText;
    if (formatSpecialAttackPower(number, &specialText))
        text.copy(specialText);

    if (mode)
        setWidgetString(mLayout, "T_OldNum_00", text);
    else
        setWidgetString(mLayout, "T_Num_00", text);
}

void NumberPart::setCompareValues(u32 value, s32 old_number, s32 new_number, s32 old_mode,
                                  s32 new_mode) {
    if (!mLayout)
        return;

    if (mTexPatternAnim)
        mTexPatternAnim->Stop(static_cast<f32>(value));
    if (mColorAnim)
        mColorAnim->StopAtMax();

    setText(old_number, 1);

    if (mNumberOldAnim) {
        if (old_mode < 2) {
            mNumberOldAnim->StopAtMin();
        } else {
            f32 frame;
            switch (old_mode) {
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
            mNumberOldAnim->Stop(frame);
        }
    }

    setText(new_number, 0);

    if (mNumberAnim) {
        if (new_mode < 2) {
            mNumberAnim->StopAtMin();
        } else {
            f32 frame;
            switch (new_mode) {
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
}

}  // namespace uking::ui
