#include "Game/UI/uiShortCutItemIconPart.h"

#include <prim/seadSafeString.h>

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiAnimator.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

ShortCutItemIconPart::ShortCutItemIconPart() {}

ShortCutItemIconPart::~ShortCutItemIconPart() {}

void ShortCutItemIconPart::init(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;

    mEquipOffAnim = mLayout->createAnimatorAuto("EquipOff", false);
    if (mEquipOffAnim)
        mEquipOffAnim->StopAtMin();

    mNumOffAnim = mLayout->createAnimatorAuto("NumOff", false);
    if (mNumOffAnim)
        mNumOffAnim->StopAtMin();

    mCategoryIconAnim = mLayout->createAnimatorAuto("CategoryIcon", false);
    if (mCategoryIconAnim)
        mCategoryIconAnim->StopAtMin();

    eui::LayoutEx* icon_now_layout = mLayout->findPartsLayout("Pa_IconNow_00");
    mIconNow.init(icon_now_layout);
    if (icon_now_layout) {
        mBombLoopAnim = icon_now_layout->createAnimatorAuto("BombLoop", true);
        if (mBombLoopAnim)
            mBombLoopAnim->StopAtMin();
    }

    mSpIcon.init(mLayout->findPartsLayout("Pa_SpIcon_00"));
    mParamPart.init(mLayout->findPartsLayout("Pa_Param_00"));
    mEffectPair.init(mLayout->findPartsLayout("Pa_IconSmoke_00"),
                     mLayout->findPartsLayout("Pa_IconElect_00"));
}

void ShortCutItemIconPart::setIconNowAnimState(s32 state) {
    setDurabilityIconAnimState(&mIconNow, state);
}

void ShortCutItemIconPart::setIconNowAnimStateWithRate(s32 state, f32 frame) {
    setDurabilityIconAnimStateFromFrameMaybe(&mIconNow, state, frame);
}

void ShortCutItemIconPart::setEquipOffAnim(bool equip_off) {
    if (!mEquipOffAnim)
        return;

    if (equip_off)
        mEquipOffAnim->StopAtMin();
    else
        mEquipOffAnim->StopAtMax();
}

void ShortCutItemIconPart::setBowNumText(s32 num) {
    if (mNumOffAnim && mNumOffAnim->mFrame != static_cast<f32>(mNumOffAnim->GetFrameSize()))
        mNumOffAnim->StopAtMax();

    sead::FixedSafeString<128> text;
    text.format("%d", num);
    setWidgetString(mLayout, "T_BowNum_00", text);
}

void ShortCutItemIconPart::resetNumOffAnim() {
    if (!mNumOffAnim)
        return;

    if (mNumOffAnim->mFrame == 0.0f)
        return;

    mNumOffAnim->StopAtMin();
}

void ShortCutItemIconPart::setSpIconFrame(f32 frame) {
    mSpIcon.setFrame(frame);
}

void ShortCutItemIconPart::closeSpIcon() {
    mSpIcon.close();
}

void ShortCutItemIconPart::setParamValue(s32 value, s32 number, s32 mode) {
    mParamPart.setValue(value, number, mode);
}

void ShortCutItemIconPart::clearParam() {
    mParamPart.setValue(-1, 0, 0);
}

void ShortCutItemIconPart::setBombLoopAnim(bool play) {
    if (play) {
        if (mBombLoopAnim && mBombLoopAnim->mRate == 0.0f)
            mBombLoopAnim->PlayAuto(1.0f);
    } else if (mBombLoopAnim && mBombLoopAnim->mRate != 0.0f) {
        mBombLoopAnim->StopAtMin();
    }
}

void ShortCutItemIconPart::setBombLoopAnimAtFrame(f32 frame, bool play) {
    if (play) {
        if (mBombLoopAnim)
            mBombLoopAnim->PlayFromFrame(frame, eui::Animator::PlayType::Loop, 1.0f);
    } else if (mBombLoopAnim && mBombLoopAnim->mRate != 0.0f) {
        mBombLoopAnim->StopAtMin();
    }
}

void ShortCutItemIconPart::setCategoryIconFrame(u32 frame) {
    if (mCategoryIconAnim)
        mCategoryIconAnim->Stop(static_cast<f32>(frame));
}

nn::ui2d::Material* ShortCutItemIconPart::getIconNowPaneMaterial() {
    return getItemIconPaneMaterial(&mIconNow);
}

f32 ShortCutItemIconPart::getBombLoopAnimFrameMaybe() const {
    if (mBombLoopAnim && mBombLoopAnim->mRate != 0.0f)
        return mBombLoopAnim->mFrame;

    return 0.0f;
}

f32 ShortCutItemIconPart::getIconNowAnimFrameMaybe() {
    return getDurabilityIconAnimFrameMaybe(&mIconNow);
}

eui::LayoutEx* ShortCutItemIconPart::getOpenEffectLayoutMaybe(s32 index) {
    if (!mEffectPair.isOpenMaybe(index))
        return nullptr;

    return mEffectPair.getLayout(index);
}

}  // namespace uking::ui
