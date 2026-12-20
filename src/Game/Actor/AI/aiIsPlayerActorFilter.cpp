#include "Game/Actor/AI/aiIsPlayerActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsPlayerActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    return ksys::act::isPlayerProfile(&source->getTargetLink());
}

}  // namespace uking::ai
