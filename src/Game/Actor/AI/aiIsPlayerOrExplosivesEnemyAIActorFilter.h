#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Matches awareness sources that refer to the player or to an enemy that carries explosives.
class IsPlayerOrExplosivesEnemyAIActorFilter : public ksys::act::AwarenessFilter {
public:
    IsPlayerOrExplosivesEnemyAIActorFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsPlayerOrExplosivesEnemyAIActorFilter, 0x28);

}  // namespace uking::ai
