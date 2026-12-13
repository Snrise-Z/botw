#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"

namespace uking::ai {

/// Matches awareness sources that refer to the player actor.
class IsPlayerActorFilter : public ksys::act::AwarenessFilter {
public:
    IsPlayerActorFilter() = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
