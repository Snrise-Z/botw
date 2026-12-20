#pragma once

#include "KingSystem/ActorSystem/Awareness/actAwarenessFilter.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/Utils/Types.h"

namespace uking::ai {

/// Matches awareness sources that refer to the player or to a horse that is being ridden.
class IsPlayerOrRiddenHorseActorFilter : public ksys::act::AwarenessFilter {
public:
    IsPlayerOrRiddenHorseActorFilter();
    ~IsPlayerOrRiddenHorseActorFilter() override;

    bool isMatch(ksys::act::AwarenessSource* source) override;
};
KSYS_CHECK_SIZE_NX150(IsPlayerOrRiddenHorseActorFilter, 0x28);

}  // namespace uking::ai
