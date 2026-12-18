#pragma once

#include <basis/seadTypes.h>
#include <prim/seadSafeString.h>
#include "Game/UI/uiItemSpIconListPart.h"
#include "Game/UI/uiItemSpIconNumPart.h"
#include "Game/UI/uiPartBase.h"
#include "Game/UI/uiStarNumWidget.h"
#include "KingSystem/Utils/Types.h"

namespace eui {
class Animator;
class LayoutEx;
class LetterAnimControl;
class TraceGaugeControl;
}  // namespace eui

namespace sead {
class Heap;
}  // namespace sead

namespace uking::ui {

struct ArmorInfo;
struct WeaponStats;
class PouchItem;

/// Displays the equipment stats of the item received in the "get item" window.
class MessageGetGearPart : public PartBase {
    NN_RUNTIME_TYPEINFO(PartBase)

public:
    explicit MessageGetGearPart(eui::LayoutEx* owner);
    ~MessageGetGearPart() override;

    void init(sead::Heap* heap);

    void setRecoverGaugeControl(eui::TraceGaugeControl* control);
    void setItemNameAndDescription(const sead::SafeString& name);
    void setCookNameAndDescription(const sead::SafeString& name);
    void setPouchItemNameAndDescription(const PouchItem& item);
    /// Sets the item parameter display type: stops the parameter animator on the matching frame
    /// and hides the armour stars unless the type is 2 (armour).
    void setParamType(u32 type);
    /// Moves the equipment animation to its last frame if @a equip is set, or to its first frame
    /// otherwise.
    void setEquipAnim(bool equip);
    /// Shows or hides the item parameter display, including its animator and armour stars.
    void setParamVisible(bool visible);

    void setWeaponStatsFromPouchItem(const PouchItem& item);
    void setWeaponStatsFromName(const sead::SafeString& name);
    void setArmorStatsFromPouchItem(const PouchItem& item);
    void setArmorStatsFromName(const sead::SafeString& name);
    void setHitPointRecover(int hit_point_recover);

    /// Fills in the time until the Master Sword recovers.
    void setMasterSwordRecoverTimeInfoText();
    /// Fills in the remaining recharge time of the item's ability.
    void setAbilityRechargeTimeText(f32 seconds);

private:
    eui::Animator* mParamNumAnim = nullptr;                  // 0x130
    eui::Animator* mEquipAnim = nullptr;                     // 0x138
    eui::Animator* mVisibleAnim = nullptr;                   // 0x140
    eui::LetterAnimControl* mCaptionControl = nullptr;       // 0x148
    eui::TraceGaugeControl* mRecoverGaugeControl = nullptr;  // 0x150
    ItemSpIconNumPart mSpIconNumPart;                        // 0x158
    ItemSpIconListPart mSpIconListPart;                      // 0x190
    eui::LayoutEx* mRecoverTimeLayout = nullptr;             // 0x1c8
    eui::Animator* mRecoverTimeColorAnim = nullptr;          // 0x1d0
    StarNumWidget mStarNumWidget;                            // 0x1d8
};
KSYS_CHECK_SIZE_NX150(MessageGetGearPart, 0x1f0);

}  // namespace uking::ui
