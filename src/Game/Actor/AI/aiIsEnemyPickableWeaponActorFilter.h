#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor is a weapon that an enemy is able to pick up.
class IsEnemyPickableWeaponActorFilter : public ksys::act::AwarenessFilter {
public:
    IsEnemyPickableWeaponActorFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsEnemyPickableWeaponActorFilter, 0x28);

}  // namespace uking::ai
