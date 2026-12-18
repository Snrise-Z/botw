#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace uking::action {

/// An awareness filter that only accepts sources whose tracked actor is a player-profile actor.
class IsPlayerProfileActorFilter : public ksys::act::AwarenessFilter {
public:
    ~IsPlayerProfileActorFilter() override;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::action
