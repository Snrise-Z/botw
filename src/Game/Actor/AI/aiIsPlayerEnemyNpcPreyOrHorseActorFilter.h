#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Matches awareness sources that refer to the player, an enemy, an NPC, prey or a horse.
class IsPlayerEnemyNpcPreyOrHorseActorFilter : public ksys::act::AwarenessFilter {
public:
    IsPlayerEnemyNpcPreyOrHorseActorFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsPlayerEnemyNpcPreyOrHorseActorFilter, 0x28);

}  // namespace uking::ai
