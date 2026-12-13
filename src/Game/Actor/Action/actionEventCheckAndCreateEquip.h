#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act {
class InfoData;
}

namespace uking::action {

/// Returns the equipment type of the given actor profile: 0 for swords, 1 for shields, 2 for
/// bows and 3 for profiles that are not equippable.
/// The body (0x7100116c38) has not been decompiled yet; only its signature is known.
s32 getEquipTypeFromProfile(ksys::act::InfoData* info_data, const sead::SafeString& profile);

class EventCheckAndCreateEquip : public ksys::act::ai::Action {
    SEAD_RTTI_OVERRIDE(EventCheckAndCreateEquip, ksys::act::ai::Action)
public:
    explicit EventCheckAndCreateEquip(const InitArg& arg);
    ~EventCheckAndCreateEquip() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;

    // dynamic_param at offset 0x20
    int* mSharpWeaponAddValue_d{};
    // dynamic_param at offset 0x28
    int* mSharpWeaponAddType_d{};
    // dynamic_param at offset 0x30
    sead::SafeString mTargetActorName_d{};
};

}  // namespace uking::action
