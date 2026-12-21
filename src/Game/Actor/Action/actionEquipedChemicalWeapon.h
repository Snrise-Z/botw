#pragma once

#include "Game/Actor/Action/actionEquipedAction.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class EquipedChemicalWeapon : public EquipedAction {
    SEAD_RTTI_OVERRIDE(EquipedChemicalWeapon, EquipedAction)
public:
    explicit EquipedChemicalWeapon(const InitArg& arg);
    ~EquipedChemicalWeapon() override;

    void enter_(ksys::act::ai::InlineParamPack* params) override;

protected:
    void calc_() override;

    /// @return whether the weapon's chemical energy should be drained this frame.
    bool shouldDrainChemicalEnergy();
};

}  // namespace uking::action
