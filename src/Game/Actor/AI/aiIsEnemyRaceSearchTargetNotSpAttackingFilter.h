#pragma once

#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetFilter.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::ai {

/// Excludes a player whose special attack already targets the searching actor.
class IsEnemyRaceSearchTargetNotSpAttackingFilter : public IsEnemyRaceSearchTargetFilter {
public:
    explicit IsEnemyRaceSearchTargetNotSpAttackingFilter(ksys::act::Actor* actor)
        : IsEnemyRaceSearchTargetFilter(actor) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
