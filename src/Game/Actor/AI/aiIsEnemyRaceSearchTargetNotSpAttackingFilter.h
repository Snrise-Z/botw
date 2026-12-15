#pragma once

#include "Game/Actor/AI/aiIsEnemyRaceSearchTargetFilter.h"

namespace ksys::act {
class Actor;
}  // namespace ksys::act

namespace uking::ai {

/// Like IsEnemyRaceSearchTargetFilter, but rejects sources whose actor is currently the target of
/// the player's spin attack.
class IsEnemyRaceSearchTargetNotSpAttackingFilter : public IsEnemyRaceSearchTargetFilter {
public:
    explicit IsEnemyRaceSearchTargetNotSpAttackingFilter(ksys::act::Actor* actor)
        : IsEnemyRaceSearchTargetFilter(actor) {}

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
