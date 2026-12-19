#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor is an enemy that carries explosives.
class IsExplosivesEnemyAIActorFilter : public ksys::act::AwarenessFilter {
public:
    IsExplosivesEnemyAIActorFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsExplosivesEnemyAIActorFilter, 0x28);

}  // namespace uking::ai
