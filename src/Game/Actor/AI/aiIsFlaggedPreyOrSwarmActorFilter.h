#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"

namespace uking::ai {

/// Matches prey and swarms flagged as alive or in a sandstorm.
class IsFlaggedPreyOrSwarmActorFilter : public ksys::act::AwarenessFilter {
public:
    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsFlaggedPreyOrSwarmActorFilter, 0x28);

}  // namespace uking::ai
