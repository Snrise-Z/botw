#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace ksys::act {
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor is the "DgnObj_RemainsLithograghBall_AoC" remnant.
class IsRemainsLithographBallAoCActorFilter : public ksys::act::AwarenessFilter {
public:
    ~IsRemainsLithographBallAoCActorFilter() override = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
