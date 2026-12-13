#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"

namespace uking::ai {

/// Matches awareness sources that are enemies or that have been marked as search targets.
class IsEnemyOrAwarenessSearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    IsEnemyOrAwarenessSearchTargetFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
