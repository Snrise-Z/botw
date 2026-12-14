#pragma once

#include <prim/seadBitFlag.h>
#include "Game/Actor/actGiantArmorDamageRateProvider.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class BaseProc;
}

namespace uking::act {

class GiantArmor;

/// Chemical state of a GiantArmor: the armour, the element flags derived from the attacks it has
/// received, and the object that overrides its damage rate.
struct GiantArmorChemicalState {
    /* 0x00 */ GiantArmor* mActor;
    /* 0x08 */ sead::BitFlag16 mFlags;
    /* 0x10 */ GiantArmorDamageRateProvider* mDamageRateProvider;
};
KSYS_CHECK_SIZE_NX150(GiantArmorChemicalState, 0x18);

/// Updates @a state's element flags depending on whether @a attacker has hit one of the armour's
/// slots. @a attacker may be null.
void updateGiantArmorChemicalFlags(GiantArmorChemicalState* state, ksys::act::BaseProc* attacker);

}  // namespace uking::act
