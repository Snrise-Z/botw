#include "Game/Actor/AI/aiIsPlayerOrNpcActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsPlayerOrNpcActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    auto* link = &source->getTargetLink();
    return ksys::act::isPlayerProfile(link) || ksys::act::isNPCProfile(link);
}

}  // namespace uking::ai
