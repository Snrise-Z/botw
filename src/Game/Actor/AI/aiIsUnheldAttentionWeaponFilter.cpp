#include "Game/Actor/AI/aiIsUnheldAttentionWeaponFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

bool IsUnheldAttentionWeaponFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    if (!ksys::act::isWeaponProfile(&source->getTargetLink()))
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(&source->getTargetLink(), &accessor);

    if (uking::act::Weapon::hasParentActor(accessor))
        return false;

    if (accessor.hasTag(ksys::act::tags::CanPullOutGiantObject))
        return false;

    return !uking::act::Weapon::checkForbidAttentionSignal(accessor);
}

}  // namespace uking::ai
