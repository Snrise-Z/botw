#include "Game/Actor/AI/aiIsPickableWeaponOrGrabbableActorFilter.h"

#include <prim/seadRuntimeTypeInfo.h>

#include "Game/Actor/actWeapon.h"
#include "KingSystem/ActorSystem/Attention/actAttCheckArg.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessSource.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actActorUtil.h"
#include "KingSystem/ActorSystem/actTag.h"

namespace uking::ai {

bool IsPickableWeaponOrGrabbableActorFilter::isMatch(ksys::act::AwarenessSource* source) {
    if (!sead::IsDerivedFrom<ksys::act::AwarenessSource>(source))
        return false;

    auto* link = &source->getTargetLink();

    if (ksys::act::isWeaponProfile(link)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);
        if (uking::act::Weapon::hasParentActor(accessor))
            return false;
        return !accessor.hasTag(ksys::act::tags::CanPullOutGiantObject);
    }

    if (ksys::act::isGrabAttClientEnabled(mActor, link)) {
        ksys::act::ActorLinkConstDataAccess accessor;
        ksys::act::acquireActor(link, &accessor);

        ksys::act::AttCheckArg arg;
        arg.isGrab = true;
        arg.canGrabHeavy = mCanGrabHeavy;
        arg.isForced = true;

        if (!accessor.checkAttClient("Grab", mActor, arg, false))
            return false;
        return !accessor.checkFlag2(0x1e);
    }

    if (!mAcceptAttached)
        return false;

    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    return accessor.checkFlag2(0x1e);
}

}  // namespace uking::ai
