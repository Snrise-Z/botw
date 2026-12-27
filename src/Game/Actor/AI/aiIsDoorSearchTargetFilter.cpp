#include "Game/Actor/AI/aiIsDoorSearchTargetFilter.h"

#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

bool IsDoorSearchTargetFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;
    return ksys::act::isDoor(&source->getTargetLink());
}

}  // namespace uking::ai
