#pragma once

#include <nn/font/font_Util.h>
#include <prim/seadSafeString.h>

#include "Game/UI/uiItemSpIconListPart.h"
#include "Game/UI/uiItemSpIconNumPart.h"
#include "Game/UI/uiNumberPart.h"
#include "Game/UI/uiPartBase.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
class TraceGaugeControl;
}  // namespace eui

namespace sead {
class Heap;
}

namespace uking::ui {

struct ArmorInfo;
struct CookEffectDisplayInfo;

/// The item name and parameter panel of the shop's item info screen. It shows the name of the
/// selected item and, depending on the item kind, its attack/guard power, defence or cooking
/// effect.
class PaShopItemNamePart : public PartBase {
public:
    NN_RUNTIME_TYPEINFO(PartBase)

public:
    explicit PaShopItemNamePart(eui::LayoutEx* owner);
    ~PaShopItemNamePart() override;

    void init(sead::Heap* heap);

    void setParamHeartPart(eui::TraceGaugeControl* control);
    void setItemName(const sead::SafeString& name);
    void setCookName(const sead::SafeString& name);
    void setWeaponParams(const sead::SafeString& name);
    void setArmorParams(const sead::SafeString& name, const sead::SafeString& old_name, bool flag);
    void setArmorUpgradeParams(const sead::SafeString& name, const sead::SafeString& old_name,
                               bool flag_a, bool flag_b);
    /// @return whether a heart-recovering food item's gauge was set up.
    bool setHeartRecoverParams(const sead::SafeString& name);
    void setFoodParams(const CookEffectDisplayInfo& info);
    void resetParamDisplay();

private:
    eui::Animator* mEquipAnimator = nullptr;         // 0x130
    eui::Animator* mItemParamNumAnimator = nullptr;  // 0x138
    NumberPart mParamNumPart;                        // 0x140
    eui::TraceGaugeControl* mHeartPart = nullptr;    // 0x170
    ItemSpIconNumPart mSpIconNumPart;                // 0x178
    ItemSpIconListPart mSpIconListPart;              // 0x1b0
};
KSYS_CHECK_SIZE_NX150(PaShopItemNamePart, 0x1e8);

}  // namespace uking::ui
