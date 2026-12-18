#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"

namespace uking::ai {

/// Matches awareness sources that are weapons the player put down, or remote bombs.
class IsPlayerPutWeaponOrRemoteBombSearchTargetFilter : public ksys::act::AwarenessFilter {
public:
    IsPlayerPutWeaponOrRemoteBombSearchTargetFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
