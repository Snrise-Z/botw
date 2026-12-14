#include "Game/UI/uiScreenFadeStatus.h"

#include <math/seadMathCalcCommon.h>
#include <nn/ui2d/ui2d_Pane.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/AOC/aocManager.h"
#include "KingSystem/GameData/gdtCommonFlagsUtils.h"
#include "KingSystem/GameData/gdtSpecialFlags.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiGrammar.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

ScreenFadeStatus::Config sConfig;

ScreenFadeStatus::ScreenFadeStatus() = default;

ScreenFadeStatus::~ScreenFadeStatus() {
    mAncientTexPatterns.freeBuffer();
    mNumTexPatterns.freeBuffer();
}

// NON_MATCHING: the compiler materialises the addresses of the block-scope "TexPattern" strings
// differently (the original folds them onto the config object).
void ScreenFadeStatus::initializeImpl(sead::Heap* heap) {
    mHeartAnimator = mLayout->createAnimatorAuto("HeartNum", true);
    mStaminaAnimator = mLayout->createAnimatorAuto("GanbariNum", true);

    mAncientTexPatterns.tryAllocBuffer(4, heap);
    for (s32 i = 0; i < 4; ++i) {
        sead::FormatFixedSafeString<16> name("Pa_Ancient_%02d", i);
        static sead::SafeString ancientTexPatternAnimName{"TexPattern"};
        mAncientTexPatterns[i].mLayout = findPartsLayout_(name.cstr());
        if (mAncientTexPatterns[i].mLayout)
            mAncientTexPatterns[i].mAnimator =
                mAncientTexPatterns[i].mLayout->tryCreateAnimatorAuto(
                    ancientTexPatternAnimName.cstr(), true);
    }

    for (s32 i = 0; i < sConfig.mAncients.size(); ++i)
        mAncients.pushBack(&sConfig.mAncients[i]);

    mDLCLayout = findPartsLayout_("Pa_DLC_00");

    mNumTexPatterns.tryAllocBuffer(4, heap);
    for (s32 i = 0; i < 4; ++i) {
        sead::FormatFixedSafeString<16> name("Pa_Num_%02d", i);
        static sead::SafeString numTexPatternAnimName{"TexPattern"};
        mNumTexPatterns[i].mLayout = findPartsLayout_(name.cstr());
        if (mNumTexPatterns[i].mLayout)
            mNumTexPatterns[i].mAnimator = mNumTexPatterns[i].mLayout->tryCreateAnimatorAuto(
                numTexPatternAnimName.cstr(), true);
    }
}

const char* ScreenFadeStatus::getLayoutName_() const {
    return sConfig.mLayoutName.cstr();
}

bool ScreenFadeStatus::isPlayPartsInOut_() const {
    return true;
}

// NON_MATCHING: the unreachable switch default computes the visibility flag with an extra
// instruction.
void ScreenFadeStatus::onOpenStart() {
    if (mHeartAnimator) {
        const s32 maxHart = ksys::gdt::getFlag_MaxHartValue(false);
        const f32 frame = sead::Mathf::clamp(static_cast<f32>(maxHart / 4), 0.0f,
                                             static_cast<f32>(mHeartAnimator->GetFrameSize()));
        mHeartAnimator->Stop(frame);
    }

    if (mStaminaAnimator) {
        const s32 stamina = static_cast<s32>(ksys::gdt::getFlag_StaminaMax(false)) - 1000;
        const f32 frame = sead::Mathf::clamp(static_cast<f32>(stamina / 200), 0.0f,
                                             static_cast<f32>(mStaminaAnimator->GetFrameSize()));
        mStaminaAnimator->Stop(frame);
    }

    s32 numAncientLayouts = 0;
    for (s32 i = 3; i >= 0; --i) {
        const bool clear = ksys::gdt::getBoolByKey(mAncients[i]->clearFlag, false);
        if (mAncientTexPatterns[numAncientLayouts].mLayout && clear) {
            mAncientTexPatterns[numAncientLayouts].mLayout->GetPane()->Show();
            if (mAncientTexPatterns[numAncientLayouts].mAnimator)
                mAncientTexPatterns[numAncientLayouts].mAnimator->Stop(mAncients[i]->stopFrame);
            ++numAncientLayouts;
        }
    }

    for (s32 i = numAncientLayouts; i < 4; ++i)
        mAncientTexPatterns[i].mLayout->GetPane()->Hide();

    if (mDLCLayout) {
        const bool show = ksys::aoc::Manager::instance()->hasAoc3() &&
                          ksys::gdt::getFlag_IsGet_Obj_Motorcycle(false);
        if (show)
            mDLCLayout->GetPane()->Show();
        else
            mDLCLayout->GetPane()->Hide();
    }

    s32 numNumLayouts = 0;
    for (s32 i = 0; i < 4; ++i) {
        s32 value = 0;
        bool show = false;
        switch (i) {
        case 0:
            value = ksys::gdt::getS32ByKey("DungeonClearSealNum", false);
            show = ksys::gdt::getS32ByKey("DungeonClearCounter", false) > 0;
            break;
        case 1:
            value = ksys::gdt::getS32ByKey("DungeonClearCounter", false);
            show = value != 0;
            break;
        case 2:
            value = ksys::gdt::getS32ByKey("HiddenKorok_Number", false);
            show = value != 0;
            break;
        case 3:
            value = ksys::gdt::getFlag_CurrentRupee(false);
            show = ksys::gdt::getFlag_IsGet_Rupee(false);
            break;
        default:
            show = value != 0;
            break;
        }

        if (mNumTexPatterns[numNumLayouts].mLayout && show) {
            mNumTexPatterns[numNumLayouts].mLayout->GetPane()->Show();
            if (mNumTexPatterns[numNumLayouts].mAnimator)
                mNumTexPatterns[numNumLayouts].mAnimator->Stop(static_cast<f32>(i));

            sead::FixedStringBuilder<32> builder;
            eui::Grammar::formatNumberWithDelimiter(&builder, value);
            setWidgetString(mNumTexPatterns[numNumLayouts].mLayout, "T_Num_00", builder);

            ++numNumLayouts;
        }
    }

    for (s32 i = numNumLayouts; i < 4; ++i)
        mNumTexPatterns[i].mLayout->GetPane()->Hide();
}

}  // namespace uking::ui
