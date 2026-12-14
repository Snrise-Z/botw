#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"

namespace uking::ai {

/// Matches awareness sources that refer to a living enemy, wolf or bear actor.
class IsAliveEnemyOrWolfOrBearActorFilter : public ksys::act::AwarenessFilter {
public:
    IsAliveEnemyOrWolfOrBearActorFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
