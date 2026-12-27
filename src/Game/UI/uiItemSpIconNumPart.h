#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiItemSpIconPart.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::act {
struct WeaponModifierInfo;
}

namespace uking::ui {

struct ArmorInfo;
struct WeaponStats;

void setWeaponBonusText(eui::LayoutEx* layout, const sead::SafeString& widget_name,
                        const act::WeaponModifierInfo& modifier);
void setWeaponBonusNameText(eui::LayoutEx* layout, const sead::SafeString& widget_name,
                            const ArmorInfo& info);
bool getWeaponModifierBonusIconFrame(const act::WeaponModifierInfo& modifier, bool is_bow,
                                     f32* frame);

/// The small special icon with a numeric bonus value shown next to a weapon or a piece of armour.
class ItemSpIconNumPart {
public:
    ItemSpIconNumPart();
    virtual ~ItemSpIconNumPart();

    void init(eui::LayoutEx* layout);
    void setWeaponBonus(const WeaponStats& stats, bool is_bow, bool equipped);
    void hideMaybe();
    void setArmorBonus(const ArmorInfo& info, bool equipped);

private:
    void setIconAndColor(f32 frame, bool equipped);

    eui::LayoutEx* mLayout = nullptr;     // 0x08
    eui::Animator* mNumAnim = nullptr;    // 0x10
    eui::Animator* mColorAnim = nullptr;  // 0x18
    ItemSpIconPart mIcon;                 // 0x20
};
KSYS_CHECK_SIZE_NX150(ItemSpIconNumPart, 0x38);

}  // namespace uking::ui
