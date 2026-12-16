#include "Game/Actor/AI/aiHaveNoWeaponSelector.h"

#include "Game/Actor/AI/aiUtil.h"

namespace uking::ai {

HaveNoWeaponSelector::HaveNoWeaponSelector(const InitArg& arg) : EquipHaveSelector(arg) {}

HaveNoWeaponSelector::~HaveNoWeaponSelector() = default;

bool HaveNoWeaponSelector::hasNoEquipment() const {
    return isUnarmed(mActor);
}

}  // namespace uking::ai
