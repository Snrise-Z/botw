#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace ksys::act {
class AwarenessSource;
}  // namespace ksys::act

namespace uking::ai {

/// Matches awareness sources whose actor is a flying balloon.
class IsFlyingBalloonActorFilter : public ksys::act::AwarenessFilter {
public:
    ~IsFlyingBalloonActorFilter() override = default;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};

}  // namespace uking::ai
