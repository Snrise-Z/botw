#pragma once

#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetFilter.h"

namespace uking::ai {

/// Accepts non-living sound sources without applying the EnemyRace target restrictions.
class IsNotLivingOrEnemyRaceSearchTargetFilter : public IsEnemyRaceSearchTargetFilter {
public:
    using IsEnemyRaceSearchTargetFilter::IsEnemyRaceSearchTargetFilter;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsNotLivingOrEnemyRaceSearchTargetFilter, 0x38);

}  // namespace uking::ai
