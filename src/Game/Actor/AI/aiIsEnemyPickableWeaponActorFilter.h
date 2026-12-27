#pragma once

#include "Game/Actor/AI/aiIsUnheldAttentionWeaponFilter.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Matches awareness sources whose actor is a weapon that an enemy is able to pick up.
class IsEnemyPickableWeaponActorFilter : public IsUnheldAttentionWeaponFilter {
public:
    IsEnemyPickableWeaponActorFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsEnemyPickableWeaponActorFilter, 0x28);

}  // namespace uking::ai
