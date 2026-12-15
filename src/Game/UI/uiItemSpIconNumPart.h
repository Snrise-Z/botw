#pragma once

#include <basis/seadTypes.h>
#include "Game/UI/uiItemSpIconPart.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
}  // namespace eui

namespace uking::ui {

struct ArmorInfo;
struct WeaponStats;

/// The small special icon with a numeric bonus value shown next to a weapon or a piece of armour.
class ItemSpIconNumPart {
public:
    ItemSpIconNumPart();
    virtual ~ItemSpIconNumPart();

    void init(eui::LayoutEx* layout);
    void setWeaponBonus(const WeaponStats& stats, bool is_bow, bool flag);
    void hideMaybe();
    void setArmorBonus(const ArmorInfo& info, bool flag);

private:
    eui::LayoutEx* mLayout = nullptr;     // 0x08
    eui::Animator* mNumAnim = nullptr;    // 0x10
    eui::Animator* mColorAnim = nullptr;  // 0x18
    ItemSpIconPart mIcon;                 // 0x20
};
KSYS_CHECK_SIZE_NX150(ItemSpIconNumPart, 0x38);

}  // namespace uking::ui
