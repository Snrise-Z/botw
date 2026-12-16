#pragma once

#include "Game/Actor/AI/aiEquipHaveSelector.h"

namespace uking::ai {

/// EquipHaveSelector that checks whether the actor is unarmed.
class HaveNoWeaponSelector : public EquipHaveSelector {
    SEAD_RTTI_OVERRIDE(HaveNoWeaponSelector, EquipHaveSelector)
public:
    explicit HaveNoWeaponSelector(const InitArg& arg);
    ~HaveNoWeaponSelector() override;

    bool hasNoEquipment() const override;
};

}  // namespace uking::ai
