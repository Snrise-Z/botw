#include "Game/UI/uiItemSpIconNumPart.h"

#include "Game/UI/uiUtils.h"
#include "KingSystem/System/UI/euiLayoutEx.h"

namespace uking::ui {

ItemSpIconNumPart::ItemSpIconNumPart() = default;

ItemSpIconNumPart::~ItemSpIconNumPart() = default;

void ItemSpIconNumPart::init(eui::LayoutEx* layout) {
    if (!layout)
        return;

    mLayout = layout;
    mNumAnim = mLayout->createAnimatorAuto("Num", false);
    mColorAnim = mLayout->createAnimatorAuto("Color", false);
    mIcon.init(mLayout->findPartsLayout("Pa_SpIcon_00"));
}

inline void ItemSpIconNumPart::setIconAndColor(f32 frame, bool equipped) {
    mIcon.setFrame(frame);
    if (mColorAnim) {
        if (equipped)
            mColorAnim->StopAtMax();
        else
            mColorAnim->StopAtMin();
    }
}

void ItemSpIconNumPart::setWeaponBonus(const WeaponStats& stats, bool is_bow, bool equipped) {
    if (!mLayout)
        return;
    if (!stats.modifier.flags.getDirect()) {
        hideMaybe();
        return;
    }

    if (mNumAnim)
        mNumAnim->StopAtMax();
    setWeaponBonusText(mLayout, "T_Text_00", stats.modifier);
    f32 frame = -1.0f;
    getWeaponModifierBonusIconFrame(stats.modifier, is_bow, &frame);
    setIconAndColor(frame, equipped);
}

void ItemSpIconNumPart::hideMaybe() {
    if (mNumAnim)
        mNumAnim->StopAtMin();
}

void ItemSpIconNumPart::setArmorBonus(const ArmorInfo& info, bool equipped) {
    if (!mLayout)
        return;
    if (info.bonus_id == -1) {
        hideMaybe();
        return;
    }

    if (mNumAnim)
        mNumAnim->StopAtMax();
    setWeaponBonusNameText(mLayout, "T_Text_00", info);
    f32 frame = -1.0f;
    getBonusIconFrame_0(info.bonus_id, &frame);
    setIconAndColor(frame, equipped);
}

}  // namespace uking::ui
