#include "Game/Actor/AI/aiIsPressBreakByEnNpcActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

bool IsPressBreakByEnNpcActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    return ksys::act::hasTag(&source->getTargetLink(), ksys::act::tags::IsPressBreakByEnNPC);
}

}  // namespace uking::ai
