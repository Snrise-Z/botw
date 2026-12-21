#include "Game/Actor/AI/aiIsPlacedItemEatSearchTargetFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actActorUtil.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"

namespace uking::ai {

// NON_MATCHING: the source pointer and the result are kept in opposite registers and the accessor
// fields are zeroed in a different order; the calls, their order and the returned values are
// identical.
bool IsPlacedItemEatSearchTargetFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    auto* link = &source->getTargetLink();

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);

    if (!uking::act::isEatTarget(mActor, link, -1))
        return false;

    if (uking::act::getLinkActorAIBool(link, "IsPlayerPut") ||
        uking::act::getLinkActorBoolParam(link, "IsDrop") || ksys::act::isWeaponProfile(link))
        return true;

    return accessor.checkFlag2(0x1a);
}

}  // namespace uking::ai
